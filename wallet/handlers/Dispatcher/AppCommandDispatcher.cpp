/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "AppCommandDispatcher.h"
#include "Core/ISessionQuota.h"
#include "Factory/DapTaskRunner.h"
#include "Helpers/CommandKeys.h"

#include <QDebug>
#include <QJsonDocument>

#define LOG_TAG "[AppCommandDispatcher]"

namespace CommandExecution {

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
    
    // Default read handler - direct execution via DapTaskRunner
    m_readHandler = [](const CommandRequest& request,
                       const ICommandDescriptor* descriptor,
                       bool needsApproval) {
        Q_UNUSED(needsApproval)
        
        QString commandClass = descriptor ? descriptor->workerClassName() : request.commandName;
        
        qInfo() << LOG_TAG << "Executing (read):" << commandClass;
        
        // Commands return unified UI format - Web3 postprocessing is done in Web3Method
        DapTaskRunner::run(commandClass, request.params,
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
    
    // Default to UI session if none provided
    if (!req.session) {
        req.session = m_uiSession.get();
    }
    
    qInfo() << LOG_TAG << "Dispatching:" << req.requestId 
            << "command:" << req.commandName
            << "session:" << req.session->sessionId();
    
    processRequest(std::move(req));
}

void AppCommandDispatcher::execute(const QString& commandName,
                                    const QVariantMap& params,
                                    std::function<void(const QVariant&)> onResult) {
    executeWithSession(commandName, params, m_uiSession.get(), onResult);
}

void AppCommandDispatcher::executeWithSession(const QString& commandName,
                                               const QVariantMap& params,
                                               IExecutionSession* session,
                                               std::function<void(const QVariant&)> onResult,
                                               std::function<void(int, const QString&)> onError) {
    CommandRequest request;
    request.commandName = commandName;
    request.params = params;
    request.session = session ? session : m_uiSession.get();
    request.onSuccess = onResult;
    request.onError = onError;
    
    dispatch(request);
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
        handleError(request, -32600, "Permission denied by session");
        return;
    }
    
    // Step 3: Check quotas (basic check without params)
    if (request.session && descriptor) {
        for (const auto& quota : request.session->quotas()) {
            QuotaCheckResult result = quota->check(descriptor, request.params);
            if (!result.allowed) {
                handleError(request, -32000, result.message);
            return;
        }
        }
    }
    
    // Step 4: Determine if approval needed
    bool approval = needsApproval(request, descriptor);
    
    // Step 5: Call appropriate handler
    if (type == CommandType::Write && m_writeHandler) {
        m_writeHandler(request, descriptor, approval);
    } else if (m_readHandler) {
        m_readHandler(request, descriptor, approval);
    } else {
        handleError(request, -32603, "No handler registered for command type");
    }
    
    // Record execution in session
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

bool AppCommandDispatcher::needsApproval(const CommandRequest& request,
                                             const ICommandDescriptor* descriptor) {
    // Unknown commands - use default behavior
    if (!descriptor) {
        return false;
    }
    
    // Read commands never need approval
    if (descriptor->type() == CommandType::Read) {
        return false;
    }
    
    // Check descriptor's requirement
    ApprovalRequirement requirement = descriptor->approvalRequirement();
    if (requirement == ApprovalRequirement::None) {
        return false;
    }
    if (requirement == ApprovalRequirement::Required) {
    return true;
}

    // Optional - check session quotas
    return request.session->needsApproval(descriptor, request.params);
}

void AppCommandDispatcher::handleError(const CommandRequest& request, 
                                        int code, 
                                        const QString& message) {
    qWarning() << LOG_TAG << "Error:" << request.requestId 
               << "code:" << code << "message:" << message;
    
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
