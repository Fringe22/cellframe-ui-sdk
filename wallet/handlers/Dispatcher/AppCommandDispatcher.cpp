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
#include "Helpers/CommandKeys.h"

#include <QDebug>
#include <QJsonDocument>

#define LOG_TAG "[AppCommandDispatcher]"

namespace CommandExecution {

// ==================== CommandRequest Factory Methods ====================

CommandRequest CommandRequest::forSession(const QString& commandName,
                                          const QVariantMap& params,
                                          IExecutionSession* session,
                                          std::function<void(const QVariant&)> onSuccess,
                                          std::function<void(int, const QString&)> onError) {
    Q_ASSERT_X(session != nullptr, "CommandRequest::forSession", 
               "Session must not be nullptr! Use forUI() or forSystem() for default sessions.");
    return CommandRequest(commandName, params, session, onSuccess, onError);
}

CommandRequest CommandRequest::forUI(const QString& commandName,
                                     const QVariantMap& params,
                                     std::function<void(const QVariant&)> onSuccess,
                                     std::function<void(int, const QString&)> onError) {
    return forSession(commandName, params, AppCommandDispatcher::instance()->uiSession(), onSuccess, onError);
}

CommandRequest CommandRequest::forSystem(const QString& commandName,
                                         const QVariantMap& params,
                                         std::function<void(const QVariant&)> onSuccess,
                                         std::function<void(int, const QString&)> onError) {
    return forSession(commandName, params, SessionRegistry::instance()->systemSession(), onSuccess, onError);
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
    // Handlers must be set via setWriteCommandHandler/setReadCommandHandler
    // CommandRouter::initialize() sets both handlers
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
    
    // Session is REQUIRED - use factory methods: forUI(), forSystem(), forSession()
    Q_ASSERT_X(req.session != nullptr, "AppCommandDispatcher::dispatch",
               "Session is null. Use CommandRequest::forUI(), forSystem(), or forSession()!");
    
    qInfo() << LOG_TAG << "Dispatching:" << req.requestId 
            << "command:" << req.commandName
            << "session:" << req.session->sessionId()
            << "source:" << static_cast<int>(req.session->source());
    
    processRequest(std::move(req));
}

// ==================== Pipeline ====================

void AppCommandDispatcher::processRequest(CommandRequest request) {
    // Step 1: Find command descriptor
    const ICommandDescriptor* descriptor = CommandRegistry::instance()->findCommand(request.commandName.toStdString());
    
    Q_ASSERT_X(descriptor != nullptr, "AppCommandDispatcher::processRequest",
               qPrintable(QString("Unknown command: %1. Register it in CommandRegistry.").arg(request.commandName)));
    
    CommandType type = descriptor->type();
    
    qDebug() << LOG_TAG << "Command:" << request.commandName
             << "type:" << (type == CommandType::Write ? "Write" : "Read");
    
    // Step 2: Check session permissions
    QString permError = checkPermissions(request, descriptor);
    if(!permError.isEmpty())
    {
        handleError(request, -32602, permError, -1);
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
    // Handlers MUST be set by CommandRouter::initialize() before any dispatch
    CommandHandler& handler = (type == CommandType::Write) ? m_writeHandler : m_readHandler;
    
    Q_ASSERT_X(handler != nullptr, "AppCommandDispatcher::processRequest",
               "No handler registered. Call CommandRouter::initialize() before dispatching commands.");
    
    handler(request, descriptor, quotaResult.decision);
    
    // Record execution in session (after successful dispatch, not after completion)
    if (request.session && descriptor) {
        request.session->recordExecution(descriptor, request.params);
    }
}

QString AppCommandDispatcher::checkPermissions(const CommandRequest& request,
                                               const ICommandDescriptor* descriptor) {
    // Check session can execute this command
    if(!request.session->canExecuteCommand(descriptor))
    {
        qWarning() << LOG_TAG << "Session" << request.session->sessionId()
                   << "cannot execute" << QString::fromStdString(descriptor->commandName());
        return QString("Command '%1' is not allowed for this session")
            .arg(QString::fromStdString(descriptor->commandName()));
    }

    // System sessions skip existence and access checks
    bool isSystem = (request.session->source() == SessionSource::Internal);
    if(isSystem)
    {
        return QString();
    }

    // Check network existence and access
    QString network = request.params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(!network.isEmpty())
    {
        // Check if network exists in the system
        if(m_networkExistsChecker && !m_networkExistsChecker(network))
        {
            qWarning() << LOG_TAG << "Network not found:" << network;
            return QString("Network '%1' not found").arg(network);
        }

        // Check session access restrictions (only for restricted sessions)
        if(!request.session->canAccessNetwork(network))
        {
            QStringList allowed = request.session->allowedNetworks();
            qWarning() << LOG_TAG << "Network not available:" << network
                       << "allowed:" << allowed;
            return QString("Network '%1' is not available for this session. "
                           "Available networks: [%2]")
                .arg(network, allowed.join(", "));
        }
    }

    // Check wallet existence and access
    // Skip existence check for write commands that don't use the transaction
    // queue (e.g. DapCreateWalletCommand, DapCreateWalletNodeCommand).
    // These commands *create* the wallet, so it doesn't exist yet.
    bool skipWalletExistence = (descriptor->type() == CommandType::Write)
                            && !descriptor->usesTransactionQueue();
    QString wallet = request.params.value(Dap::KeysParam::WALLET_NAME).toString();
    if(!wallet.isEmpty())
    {
        // Check if wallet exists in the system
        if(!skipWalletExistence && m_walletExistsChecker && !m_walletExistsChecker(wallet))
        {
            qWarning() << LOG_TAG << "Wallet not found:" << wallet;
            return QString("Wallet '%1' not found").arg(wallet);
        }

        // Check session access restrictions (only for restricted sessions)
        if(!request.session->canAccessWallet(wallet))
        {
            QStringList allowed = request.session->allowedWallets();
            qWarning() << LOG_TAG << "Wallet not available:" << wallet
                       << "allowed:" << allowed;
            return QString("Wallet '%1' is not available for this session. "
                           "Available wallets: [%2]")
                .arg(wallet, allowed.join(", "));
        }
    }

    return QString();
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
    
    if(request.onError) {
        request.onError(code, message);
    } else if(request.onSuccess) {
        // Return error as JSON for backward compatibility
        QJsonObject errorObj;
        errorObj["error"] = message;
        errorObj["errorCode"] = code;
        request.onSuccess(QJsonDocument(errorObj).toJson());
    } else {
        qWarning() << LOG_TAG << "NO_CALLBACK both onError and onSuccess are null for"
                   << request.commandName << "requestId:" << request.requestId
                   << "error:" << message;
    }
    
    emit commandCompleted(request.requestId, false);
}

} // namespace CommandExecution
