/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "AppCommandDispatcher.h"
#include "Core/ISessionQuota.h"
#include "Core/INodeConfigProvider.h"
#include "Core/CommandHistoryService.h"
#include "DataManager/NodeConfig.h"
#include "Factory/DapTaskRunner.h"
#include "Factory/OperationContextBuilder.h"
#include "Helpers/CommandKeys.h"

#include <QDebug>
#include <QJsonDocument>

#define LOG_TAG "[AppCommandDispatcher]"

namespace CommandExecution {

// ==================== CommandRequest Factory Methods ====================

CommandRequest CommandRequest::forUI(const QString& commandName,
                                     const QVariantMap& params,
                                     std::function<void(const QVariant&)> onSuccess,
                                     std::function<void(int, const QString&)> onError) {
    CommandRequest req;
    req.commandName = commandName;
    req.params = params;
    req.session = AppCommandDispatcher::instance()->uiSession();
    req.onSuccess = onSuccess;
    req.onError = onError;
    return req;
}

CommandRequest CommandRequest::forSystem(const QString& commandName,
                                         const QVariantMap& params,
                                         std::function<void(const QVariant&)> onSuccess,
                                         std::function<void(int, const QString&)> onError) {
    CommandRequest req;
    req.commandName = commandName;
    req.params = params;
    req.session = SessionRegistry::instance()->systemSession();
    req.onSuccess = onSuccess;
    req.onError = onError;
    return req;
}

CommandRequest CommandRequest::forSession(const QString& commandName,
                                          const QVariantMap& params,
                                          IExecutionSession* session,
                                          std::function<void(const QVariant&)> onSuccess,
                                          std::function<void(int, const QString&)> onError) {
    Q_ASSERT_X(session != nullptr, "CommandRequest::forSession", 
               "Session must not be nullptr! Use forUI() or forSystem() for default sessions.");
    
    CommandRequest req;
    req.commandName = commandName;
    req.params = params;
    req.session = session;
    req.onSuccess = onSuccess;
    req.onError = onError;
    return req;
}

// ==================== AppCommandDispatcher ====================

AppCommandDispatcher* AppCommandDispatcher::s_instance = nullptr;

AppCommandDispatcher* AppCommandDispatcher::instance() {
    if (!s_instance) {
        s_instance = new AppCommandDispatcher();
    }
    return s_instance;
}

AppCommandDispatcher::AppCommandDispatcher(QObject* parent)
    : QObject(parent)
    , m_uiSession(std::make_unique<UISession>(this))
{
    qInfo() << LOG_TAG << "Initialized";
    
    // Default read handler - direct execution via DapTaskRunner with context
    m_readHandler = [this](const CommandRequest& request,
                           const ICommandDescriptor* descriptor,
                           QuotaDecision quotaDecision) {
        Q_UNUSED(quotaDecision)
        
        QString commandClass = descriptor ? descriptor->workerClassName() : request.commandName;
        
        qInfo() << LOG_TAG << "Executing (read):" << commandClass;
        
        Q_ASSERT_X(m_nodeConfigProvider != nullptr, 
                   "AppCommandDispatcher", 
                   "NodeConfigProvider not set. Call setNodeConfigProvider() before dispatching commands.");
        
        const auto& config = m_nodeConfigProvider->nodeConfig();
        
        // Build operation context with session
        auto [opContext, session] = OperationContextBuilder::create(commandClass)
            .withSession(request.session)
            .withParams(request.params)
            .withNodeUrl(config.nodeUrl)
            .withNodeMode(config.nodeMode)
            .build();
        
        // Commands return unified UI format - Web3 postprocessing is done in Web3Method
        DapTaskRunner::runWithContext(commandClass, request.params, opContext, session,
            [request](const QVariant& result) {
                if (request.onSuccess) {
                    request.onSuccess(result);
                }
            });
    };
    
    // Default write handler - same as read for now
    // TransactionModule should replace this with proper handler
    m_writeHandler = m_readHandler;
}

QString AppCommandDispatcher::generateRequestId() {
    return QString("req-%1-%2")
        .arg(++m_requestCounter)
        .arg(QDateTime::currentMSecsSinceEpoch());
}

void AppCommandDispatcher::setWriteCommandHandler(CommandHandler handler) {
    if (handler) {
        m_writeHandler = handler;
        qInfo() << LOG_TAG << "Write handler registered";
    }
}

void AppCommandDispatcher::setReadCommandHandler(CommandHandler handler) {
    if (handler) {
        m_readHandler = handler;
        qInfo() << LOG_TAG << "Read handler registered";
    }
}

// ==================== Dispatch ====================

void AppCommandDispatcher::dispatch(const CommandRequest& request) {
    CommandRequest req = request;
    
    if (req.requestId.isEmpty()) {
        req.requestId = generateRequestId();
    }
    
    // Session is REQUIRED - no silent fallback!
    // Use factory methods: CommandRequest::forUI(), forSystem(), forSession()
    if (!req.session) {
        qCritical() << LOG_TAG << "dispatch() called without session for command:" 
                    << req.commandName 
                    << "- use CommandRequest::forUI(), forSystem(), or forSession()!";
        if (req.onError) {
            req.onError(-32603, "Internal error: no session provided. Use CommandRequest factory methods.");
        }
        return;
    }
    
    qInfo() << LOG_TAG << "Dispatching:" << req.requestId 
            << "command:" << req.commandName
            << "session:" << req.session->sessionId()
            << "source:" << static_cast<int>(req.session->source());
    
    processRequest(std::move(req));
}

// ==================== Pipeline ====================

void AppCommandDispatcher::processRequest(CommandRequest request) {
    // Step 1: Find command descriptor
    const ICommandDescriptor* descriptor = CommandRegistry::instance()->findCommand(request.commandName);
    
    // Allow unknown commands (backward compatibility) - treat as read
    CommandType type = descriptor ? descriptor->type() : CommandType::Read;
    
    qDebug() << LOG_TAG << "Command:" << request.commandName
             << "type:" << (type == CommandType::Write ? "Write" : "Read")
             << "descriptor:" << (descriptor ? "found" : "not found");
    
    // Step 2: Check session permissions
    if (descriptor && !checkPermissions(request, descriptor)) {
        handleError(request, -32600, "Permission denied by session", -1);
        return;
    }
    
    // Step 3: Check quotas - SINGLE unified check
    QuotaCheckResult quotaResult = request.session 
        ? request.session->checkQuotas(descriptor, request.params)
        : QuotaCheckResult::requireApproval("No session");
    
    // Handle denied
    if (quotaResult.decision == QuotaDecision::Denied) {
        handleError(request, -32000, quotaResult.message, -1);
            return;
    }
    
    qDebug() << LOG_TAG << "Quota decision:" 
             << (quotaResult.decision == QuotaDecision::AutoApproved ? "AutoApproved" : "ApprovalRequired")
             << "message:" << quotaResult.message;
    
    // === HISTORY: Record command start ===
    int historyIndex = CommandHistoryService::instance()->recordStart(
        request.requestId,
        request.commandName,
        request.params,
        request.session,
        nullptr  // opContext is built inside handlers
    );
    
    // Wrap callbacks to record completion in history
    auto originalOnSuccess = request.onSuccess;
    auto originalOnError = request.onError;
    
    request.onSuccess = [historyIndex, originalOnSuccess](const QVariant& result) {
        // Record success in history
        CommandHistoryService::instance()->recordSuccess(historyIndex, result);
        
        // Call original callback
        if (originalOnSuccess) {
            originalOnSuccess(result);
        }
    };
    
    request.onError = [historyIndex, originalOnError](int code, const QString& msg) {
        // Record error in history
        CommandHistoryService::instance()->recordError(historyIndex, code, msg);
        
        // Call original callback
        if (originalOnError) {
            originalOnError(code, msg);
        }
    };
    
    // Step 4: Call appropriate handler with quota decision
    if (type == CommandType::Write && m_writeHandler) {
        m_writeHandler(request, descriptor, quotaResult.decision);
    } else if (m_readHandler) {
        m_readHandler(request, descriptor, quotaResult.decision);
    } else {
        handleError(request, -32603, "No handler registered for command type", historyIndex);
    }
    
    // Record execution in session (after successful dispatch, not after completion)
    if (request.session && descriptor) {
        request.session->recordExecution(descriptor, request.params);
    }
}

bool AppCommandDispatcher::checkPermissions(const CommandRequest& request,
                                             const ICommandDescriptor* descriptor) {
    if (!request.session) {
        return false;
    }
    
    // Check session can execute this command
    if (!request.session->canExecuteCommand(descriptor)) {
        qWarning() << LOG_TAG << "Session" << request.session->sessionId()
                  << "cannot execute" << descriptor->commandName();
        return false;
    }
    
    // Check network access
    QString network = request.params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if (!network.isEmpty() && !request.session->canAccessNetwork(network)) {
        qWarning() << LOG_TAG << "Session cannot access network:" << network;
        return false;
    }
    
    // Check wallet access
    QString wallet = request.params.value(Dap::KeysParam::WALLET_NAME).toString();
    if (!wallet.isEmpty() && !request.session->canAccessWallet(wallet)) {
        qWarning() << LOG_TAG << "Session cannot access wallet:" << wallet;
        return false;
    }
    
    return true;
}

void AppCommandDispatcher::handleError(const CommandRequest& request, 
                                        int code, 
                                        const QString& message,
                                        int historyIndex) {
    qWarning() << LOG_TAG << "Error:" << request.requestId 
               << "code:" << code << "message:" << message;
    
    // Record error in history if we have a valid tracking index
    if (historyIndex >= 0) {
        CommandHistoryService::instance()->recordError(historyIndex, code, message);
    }
    
    if (request.onError) {
        request.onError(code, message);
    } else if (request.onSuccess) {
        // Return error as JSON for backward compatibility
        QJsonObject errorObj;
        errorObj["error"] = message;
        errorObj["errorCode"] = code;
        request.onSuccess(QJsonDocument(errorObj).toJson());
    }
    
    emit commandCompleted(request.requestId, false);
}

} // namespace CommandExecution
