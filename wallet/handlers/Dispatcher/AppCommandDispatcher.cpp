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

#include <DapJsonCpp/DapJsonDocument.h>
#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>

#define LOG_TAG "[AppCommandDispatcher]"

namespace {

static DapJsonObject qvariantMapToDapJson(const QVariantMap& map)
{
    QJsonObject qobj = QJsonObject::fromVariantMap(map);
    QJsonDocument doc(qobj);
    std::string json = doc.toJson(QJsonDocument::Compact).toStdString();
    DapJsonDocument dapDoc = DapJsonDocument::fromJson(json);
    if(!dapDoc.hasError() && dapDoc.isObject())
        return dapDoc.object();
    return DapJsonObject();
}

} // anonymous namespace

namespace CommandExecution {

// ==================== CommandRequest Factory Methods ====================

CommandRequest CommandRequest::forSession(const QString& commandName,
                                          const QVariantMap& params,
                                          IExecutionSession* session,
                                          std::function<void(const QVariant&)> onSuccess,
                                          std::function<void(int, const QString&)> onError)
{
    Q_ASSERT_X(session != nullptr, "CommandRequest::forSession",
               "Session must not be nullptr! Use forUI() or forSystem() for default sessions.");
    return CommandRequest(commandName, params, session, onSuccess, onError);
}

CommandRequest CommandRequest::forUI(const QString& commandName,
                                     const QVariantMap& params,
                                     std::function<void(const QVariant&)> onSuccess,
                                     std::function<void(int, const QString&)> onError)
{
    return forSession(commandName, params, AppCommandDispatcher::instance()->uiSession(), onSuccess, onError);
}

CommandRequest CommandRequest::forSystem(const QString& commandName,
                                         const QVariantMap& params,
                                         std::function<void(const QVariant&)> onSuccess,
                                         std::function<void(int, const QString&)> onError)
{
    return forSession(commandName, params, SessionRegistry::instance()->systemSession(), onSuccess, onError);
}

// ==================== AppCommandDispatcher ====================

AppCommandDispatcher* AppCommandDispatcher::s_instance = nullptr;

AppCommandDispatcher* AppCommandDispatcher::instance()
{
    if(!s_instance)
    {
        s_instance = new AppCommandDispatcher();
    }
    return s_instance;
}

AppCommandDispatcher::AppCommandDispatcher(QObject* parent)
    : QObject(parent)
    , m_uiSession(std::make_unique<UISession>())
{
    qInfo() << LOG_TAG << "Initialized";
}

QString AppCommandDispatcher::generateRequestId()
{
    return QString("req-%1-%2")
        .arg(++m_requestCounter)
        .arg(QDateTime::currentMSecsSinceEpoch());
}

void AppCommandDispatcher::setWriteCommandHandler(CommandHandler handler)
{
    if(handler)
    {
        m_writeHandler = handler;
        qInfo() << LOG_TAG << "Write handler registered";
    }
}

void AppCommandDispatcher::setReadCommandHandler(CommandHandler handler)
{
    if(handler)
    {
        m_readHandler = handler;
        qInfo() << LOG_TAG << "Read handler registered";
    }
}

// ==================== Dispatch ====================

void AppCommandDispatcher::dispatch(const CommandRequest& request)
{
    CommandRequest req = request;

    if(req.requestId.isEmpty())
    {
        req.requestId = generateRequestId();
    }

    Q_ASSERT_X(req.session != nullptr, "AppCommandDispatcher::dispatch",
               "Session is null. Use CommandRequest::forUI(), forSystem(), or forSession()!");

    qInfo() << LOG_TAG << "Dispatching:" << req.requestId
            << "command:" << req.commandName
            << "session:" << QString::fromStdString(req.session->sessionId())
            << "source:" << static_cast<int>(req.session->source());

    processRequest(std::move(req));
}

// ==================== Pipeline ====================

void AppCommandDispatcher::processRequest(CommandRequest request)
{
    const ICommandDescriptor* descriptor = CommandRegistry::instance()->findCommand(request.commandName.toStdString());

    Q_ASSERT_X(descriptor != nullptr, "AppCommandDispatcher::processRequest",
               qPrintable(QString("Unknown command: %1. Register it in CommandRegistry.").arg(request.commandName)));

    CommandType type = descriptor->type();

    qDebug() << LOG_TAG << "Command:" << request.commandName
             << "type:" << (type == CommandType::Write ? "Write" : "Read");

    QString permError = checkPermissions(request, descriptor);
    if(!permError.isEmpty())
    {
        handleError(request, -32602, permError, -1);
        return;
    }

    DapJsonObject dapParams = qvariantMapToDapJson(request.params);

    QuotaCheckResult quotaResult = request.session
        ? request.session->checkQuotas(descriptor, dapParams)
        : QuotaCheckResult::requireApproval("No session");

    if(quotaResult.decision == QuotaDecision::Denied)
    {
        handleError(request, -32000, QString::fromStdString(quotaResult.message), -1);
        return;
    }

    qDebug() << LOG_TAG << "Quota decision:"
             << (quotaResult.decision == QuotaDecision::AutoApproved ? "AutoApproved" : "ApprovalRequired")
             << "message:" << QString::fromStdString(quotaResult.message);

    int historyIndex = CommandHistoryService::instance()->recordStart(
        request.requestId.toStdString(),
        request.commandName.toStdString(),
        dapParams,
        request.session,
        nullptr
    );

    auto originalOnSuccess = request.onSuccess;
    auto originalOnError = request.onError;

    request.onSuccess = [historyIndex, originalOnSuccess](const QVariant& result)
    {
        DapJsonValue dapResult(result.toString().toStdString());
        CommandHistoryService::instance()->recordSuccess(historyIndex, dapResult);

        if(originalOnSuccess)
        {
            originalOnSuccess(result);
        }
    };

    request.onError = [historyIndex, originalOnError](int code, const QString& msg)
    {
        CommandHistoryService::instance()->recordError(historyIndex, code, msg.toStdString());

        if(originalOnError)
        {
            originalOnError(code, msg);
        }
    };

    CommandHandler& handler = (type == CommandType::Write) ? m_writeHandler : m_readHandler;

    Q_ASSERT_X(handler != nullptr, "AppCommandDispatcher::processRequest",
               "No handler registered. Call CommandRouter::initialize() before dispatching commands.");

    handler(request, descriptor, quotaResult.decision);

    if(request.session && descriptor)
    {
        request.session->recordExecution(descriptor, dapParams);
    }
}

QString AppCommandDispatcher::checkPermissions(const CommandRequest& request,
                                               const ICommandDescriptor* descriptor)
{
    if(!request.session->canExecuteCommand(descriptor))
    {
        qWarning() << LOG_TAG << "Session" << QString::fromStdString(request.session->sessionId())
                   << "cannot execute" << QString::fromStdString(descriptor->commandName());
        return QString("Command '%1' is not allowed for this session")
            .arg(QString::fromStdString(descriptor->commandName()));
    }

    bool isSystem = (request.session->source() == SessionSource::Internal);
    if(isSystem)
    {
        return QString();
    }

    QString network = request.params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(!network.isEmpty())
    {
        if(m_networkExistsChecker && !m_networkExistsChecker(network))
        {
            qWarning() << LOG_TAG << "Network not found:" << network;
            return QString("Network '%1' not found").arg(network);
        }

        if(!request.session->canAccessNetwork(network.toStdString()))
        {
            auto allowed = request.session->allowedNetworks();
            QStringList allowedList;
            for(const auto& n : allowed) allowedList.append(QString::fromStdString(n));
            qWarning() << LOG_TAG << "Network not available:" << network
                       << "allowed:" << allowedList;
            return QString("Network '%1' is not available for this session. "
                           "Available networks: [%2]")
                .arg(network, allowedList.join(", "));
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

        if(!request.session->canAccessWallet(wallet.toStdString()))
        {
            auto allowed = request.session->allowedWallets();
            QStringList allowedList;
            for(const auto& w : allowed) allowedList.append(QString::fromStdString(w));
            qWarning() << LOG_TAG << "Wallet not available:" << wallet
                       << "allowed:" << allowedList;
            return QString("Wallet '%1' is not available for this session. "
                           "Available wallets: [%2]")
                .arg(wallet, allowedList.join(", "));
        }
    }

    return QString();
}

void AppCommandDispatcher::handleError(const CommandRequest& request,
                                        int code,
                                        const QString& message,
                                        int historyIndex)
{
    qWarning() << LOG_TAG << "Error:" << request.requestId
               << "code:" << code << "message:" << message;

    if(historyIndex >= 0)
    {
        CommandHistoryService::instance()->recordError(historyIndex, code, message.toStdString());
    }

    if(request.onError)
    {
        request.onError(code, message);
    }
    else if(request.onSuccess)
    {
        QJsonObject errorObj;
        errorObj["error"] = message;
        errorObj["errorCode"] = code;
        request.onSuccess(QJsonDocument(errorObj).toJson());
    }
    else
    {
        qWarning() << LOG_TAG << "NO_CALLBACK both onError and onSuccess are null for"
                   << request.commandName << "requestId:" << request.requestId
                   << "error:" << message;
    }

    emit commandCompleted(request.requestId, false);
}

} // namespace CommandExecution
