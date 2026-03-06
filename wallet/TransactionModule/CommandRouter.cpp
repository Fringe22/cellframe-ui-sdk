/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "CommandRouter.h"
#include "OperationProcessorFactory.h"
#include "DapOperationUIManager.h"
#include "DataManager/DapDataManager.h"
#include "handlers/Core/CommandRegistry.h"
#include "DapCertificateInterface.h"
#include <DapJsonCpp/DapJsonDocument.h>

#include <QDebug>
#include <QByteArray>
#include <QJsonDocument>
#include <QJsonObject>

using CommandExecution::QuotaDecision;
using CommandExecution::AppCommandDispatcher;
using CommandExecution::CommandRequest;
using CommandExecution::ICommandDescriptor;

#define LOG_TAG "[CommandRouter]"

CommandRouter* CommandRouter::s_instance = nullptr;

CommandRouter* CommandRouter::instance()
{
    if(!s_instance)
    {
        s_instance = new CommandRouter();
    }
    return s_instance;
}

CommandRouter::CommandRouter(QObject* parent)
    : QObject(parent)
    , m_uiManager(DapOperationUIManager::instance())
{
    qInfo() << LOG_TAG << "Created";
}

CommandRouter::~CommandRouter() = default;

void CommandRouter::initialize(DapDataManager* dataManager)
{
    if(m_initialized)
    {
        qWarning() << LOG_TAG << "Already initialized";
        return;
    }
    
    if(!dataManager)
    {
        qWarning() << LOG_TAG << "DataManager is null";
        return;
    }
    
    m_dataManager = dataManager;
    
    qInfo() << LOG_TAG << "Initializing...";
    
    // Setup UI manager with data manager
    m_uiManager->setDataManager(dataManager);
    
    auto* dispatcher = AppCommandDispatcher::instance();
    
    // Setup dispatcher with data manager as node config provider
    dispatcher->setNodeConfigProvider(dataManager);

    // Setup existence checkers (lazy access -
    // managers may not be created yet at init time)
    dispatcher->setNetworkExistsChecker(
        [dataManager](const QString& networkName) -> bool
        {
            auto* networkManager = dataManager->getNetworkManager();
            if(!networkManager)
                return true; // Allow if manager not ready yet
            return dataManager->getNetworkList().contains(networkName);
        });

    dispatcher->setWalletExistsChecker(
        [dataManager](const QString& walletName) -> bool
        {
            auto* walletManager = dataManager->getWalletManager();
            if(!walletManager)
                return true; // Allow if manager not ready yet
            return walletManager->getWalletsInfo().contains(walletName);
        });
    
    auto handler = [this](const CommandRequest& request,
                          const ICommandDescriptor* descriptor,
                          QuotaDecision quotaDecision) {
        route(request, descriptor, quotaDecision);
    };
    
    dispatcher->setWriteCommandHandler(handler);
    dispatcher->setReadCommandHandler(handler);
    
    m_initialized = true;
    qInfo() << LOG_TAG << "Initialized - registered with AppCommandDispatcher";
}

void CommandRouter::route(
    const CommandRequest& request,
    const ICommandDescriptor* descriptor,
    QuotaDecision quotaDecision)
{
    // All commands MUST have descriptor
    Q_ASSERT_X(descriptor != nullptr,
               "CommandRouter::route",
               qPrintable(QString("Command '%1' has no descriptor").arg(request.commandName)));
    
    Q_ASSERT_X(m_dataManager != nullptr,
               "CommandRouter::route",
               "DataManager not set. Call initialize() before routing.");
    
    QString workerClass = QString::fromStdString(descriptor->workerClassName());
    const auto* realDescriptor = CommandExecution::CommandRegistry::instance()->findCommand(workerClass.toStdString());
    if(!realDescriptor)
    {
        realDescriptor = descriptor;
    }
    
    const auto& nodeConfig = m_dataManager->nodeConfig();
    
    auto processor = OperationProcessorFactory::create(request, realDescriptor, nodeConfig);
    
    qInfo() << LOG_TAG << "Routing:" << processor->commandName()
            << "type:" << static_cast<int>(processor->operationType())
            << "session:" << (request.session ? request.session->displayName() : "null")
            << "quota:" << (quotaDecision == QuotaDecision::AutoApproved 
                           ? "AutoApproved" : "ApprovalRequired");
    
    if(!processor->prepare(m_dataManager))
    {
        handlePrepareError(processor.get(), request);
        return;
    }
    
    IOperationProcessor* rawProcessor = processor.release();
    
    if(quotaDecision == QuotaDecision::ApprovalRequired)
    {
        // Check if valid signature allows skipping user approval
        if(isSignatureValid(request))
        {
            qInfo() << LOG_TAG << "Valid signature for" << request.commandName
                    << "- skipping user approval";
            executeDirectly(rawProcessor);
        }
        else
        {
            routeToApproval(rawProcessor);
        }
    }
    else
    {
        executeDirectly(rawProcessor);
    }
}

void CommandRouter::handlePrepareError(
    IOperationProcessor* processor, 
    const CommandRequest& request)
{
    QString error = processor->lastError();
    qWarning() << LOG_TAG << "Prepare failed for:" << processor->commandName()
               << "error:" << error;

    // Send error back to the caller
    if(request.onError)
    {
        request.onError(-32602, error.isEmpty()
            ? QString("Failed to prepare command '%1'").arg(processor->commandName())
            : error);
    }
    else
    {
        qWarning() << LOG_TAG << "NO_CALLBACK onError is null for prepare error,"
                   << "command:" << processor->commandName()
                   << "requestId:" << request.requestId
                   << "(error not delivered to caller)";
    }
}

void CommandRouter::routeToApproval(IOperationProcessor* processor)
{
    qWarning() << LOG_TAG << "PENDING_APPROVAL routing to UI:" << processor->commandName()
               << "(NO response until user approves/rejects)";
    
    if(!m_uiManager->setOperation(processor))
    {
        qWarning() << LOG_TAG << "Another operation pending, rejecting:" << processor->commandName();
        processor->cancel("Another operation is pending");
    }
}

void CommandRouter::executeDirectly(IOperationProcessor* processor)
{
    qInfo() << LOG_TAG << "Auto-approving operation:" << processor->commandName();
    
    processor->execute([](const ExecutionResult&) {});
}

bool CommandRouter::isSignatureValid(const CommandExecution::CommandRequest& request) const
{
    QString signature = request.params.value("_signature").toString();
    if(signature.isEmpty())
    {
        return false;
    }
    
    if(!request.session || request.session->source() != CommandExecution::SessionSource::Web3)
    {
        return false;
    }
    
    DapJsonObject ctx = request.session->executionContext();

    std::string pKeyHashStd = ctx.value("pKeyHashCert").toString();
    if(pKeyHashStd.empty())
    {
        return false;
    }
    QString pKeyHash = QString::fromStdString(pKeyHashStd);

    DapJsonValue allowedVal = ctx.value("allowedMethods");
    if(allowedVal.isArray())
    {
        DapJsonArray allowedArr = allowedVal.toArray();
        QString web3MethodName = request.params.value("_web3MethodName").toString();
        QStringList web3MethodAliases = request.params.value("_web3MethodAliases").toStringList();

        bool methodAllowed = false;
        for(int i = 0; i < allowedArr.size(); ++i)
        {
            QString m = QString::fromStdString(allowedArr.at(i).toString());
            if(m == web3MethodName)
            {
                methodAllowed = true;
                break;
            }
        }
        if(!methodAllowed)
        {
            for(const QString& alias : web3MethodAliases)
            {
                for(int i = 0; i < allowedArr.size(); ++i)
                {
                    if(QString::fromStdString(allowedArr.at(i).toString()) == alias)
                    {
                        methodAllowed = true;
                        break;
                    }
                }
                if(methodAllowed) break;
            }
        }

        if(!methodAllowed)
        {
            qWarning() << LOG_TAG << "Method" << web3MethodName
                       << "not in allowed methods for signed session";
            return false;
        }
    }
    
    QByteArray signBytes = QByteArray::fromBase64(
        signature.toUtf8(),
        QByteArray::Base64UrlEncoding | QByteArray::OmitTrailingEquals);
    if(signBytes.isEmpty())
    {
        qWarning() << LOG_TAG << "Failed to decode signature from base64";
        return false;
    }
    
    QString signedDataStr = request.params.value("_signedData").toString();
    if(signedDataStr.isEmpty())
    {
        qWarning() << LOG_TAG << "No signed data in params";
        return false;
    }
    QByteArray dataToVerify = signedDataStr.toUtf8();
    
    bool verified = DapCertificateInterface::verifySignature(
        reinterpret_cast<const uint8_t*>(signBytes.constData()),
        static_cast<size_t>(signBytes.size()),
        dataToVerify.constData(),
        static_cast<size_t>(dataToVerify.size()),
        pKeyHash.toStdString());
    
    if(!verified)
    {
        qWarning() << LOG_TAG << "Signature verification failed for" << request.commandName;
    }
    
    return verified;
}
