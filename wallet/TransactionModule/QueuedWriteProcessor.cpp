/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "QueuedWriteProcessor.h"
#include "handlers/Core/ICommandDescriptor.h"
#include "handlers/Core/IExecutionSession.h"
#include "handlers/Core/SessionRegistry.h"
#include "TransactionQueue/DapQueueTransactionChooser.h"
#include "UIFormatters/DapUIFormatterFactory.h"
#include "DataManager/DapDataManager.h"
#include "DapCoin.h"
#include "Helpers/CommandKeys.h"

#include <QDebug>
#include <QJsonDocument>
#include <QJsonObject>

#define LOG_TAG "[QueuedWriteProcessor]"

QueuedWriteProcessor::QueuedWriteProcessor(
    const CommandExecution::CommandRequest& request,
    const CommandExecution::ICommandDescriptor* descriptor,
    const NodeConfig& nodeConfig,
    QObject* parent)
    : QObject(parent)
    , m_commandName(request.commandName)
    , m_workerClassName(descriptor ? QString::fromStdString(descriptor->workerClassName()) : request.commandName)
    , m_userParams(request.params)
    , m_session(request.session)
    , m_descriptor(descriptor)
    , m_nodeConfig(nodeConfig)
    , m_onSuccess(request.onSuccess)
    , m_onError(request.onError)
{
    // Initialize operation context
    m_context.commandName = m_workerClassName.toStdString();
    m_context.bootstrapParams = Dap::toParamMap(request.params);
    m_context.effectiveParams = Dap::toParamMap(request.params);  // Will be enriched in prepare()
    m_context.nodeUrl = nodeConfig.nodeUrl.toStdString();
    m_context.nodeMode = nodeConfig.nodeMode.toStdString();
    m_context.requestId = request.requestId.toStdString();

    Q_ASSERT_X(m_session, "QueuedWriteProcessor", "Session is required for all commands");
    Q_ASSERT_X(descriptor, "QueuedWriteProcessor", "Descriptor is required for all commands");
    m_context.sessionId = m_session->sessionId().toStdString();
    
    qInfo() << LOG_TAG << "Created for:" << m_commandName;
}

QueuedWriteProcessor::~QueuedWriteProcessor()
{
    qDebug() << LOG_TAG << "Destroyed:" << m_commandName;
}

QString QueuedWriteProcessor::displayName() const
{
    if(!m_descriptor->description().empty())
    {
        return QString::fromStdString(m_descriptor->description());
    }
    return m_commandName;
}

bool QueuedWriteProcessor::prepare(DapDataManager* dataManager)
{
    if (m_prepared) {
        return true;
    }
    
    Q_ASSERT_X(dataManager, "QueuedWriteProcessor::prepare", "Data manager not found");
    
    qInfo() << LOG_TAG << "Preparing (enriching):" << m_commandName;
    
    if (!enrichWalletData(dataManager)) {
        return false;
    }
    
    if (!enrichFeeData(dataManager)) {
        return false;
    }
    
    // Set routing context
    if (m_context.nodeUrl.empty()) {
        m_context.nodeUrl = dataManager->nodeConfig().nodeUrl.toStdString();
    }
    if (m_context.nodeMode.empty()) {
        m_context.nodeMode = dataManager->nodeConfig().nodeMode.toStdString();
    }
    if (m_context.dataPath.empty()) {
        m_context.dataPath = dataManager->getDataPath().toStdString();
    }

    m_prepared = true;

    auto feeIt = m_context.effectiveParams.find(Dap::KeysParam::FEE);
    QString feeStr = (feeIt != m_context.effectiveParams.end())
        ? QString::fromStdString(feeIt->second) : QString();
    qInfo() << LOG_TAG << "Enrichment complete:"
            << "walletAddress=" << QString::fromStdString(m_context.walletAddress)
            << "fee=" << feeStr;
    
    return true;
}

bool QueuedWriteProcessor::enrichWalletData(DapDataManager* dm)
{
    QVariantMap effective = m_userParams;
    
    QString walletName = effective.value(Dap::KeysParam::WALLET_NAME).toString();
    if (walletName.isEmpty()) {
        m_lastError = tr("Wallet name is empty");
        finishWithError(2, m_lastError);
        return false;
    }
    
    QString network = effective.value(Dap::KeysParam::NETWORK_NAME).toString();
    if (network.isEmpty()) {
        m_lastError = tr("Network is empty");
        finishWithError(3, m_lastError);
        return false;
    }
    
    // Validate network
    auto networkManager = dm->getNetworkManager();
    Q_ASSERT_X(networkManager, "QueuedWriteProcessor", "Network manager not found");
    
    QStringList netList = networkManager->getNetworkList();
    if (!netList.contains(network)) {
        m_lastError = tr("Network %1 not found").arg(network);
        finishWithError(4, m_lastError);
        return false;
    }
    
    // Enrich wallet data
    auto walletManager = dm->getWalletManager();
    Q_ASSERT_X(walletManager, "QueuedWriteProcessor", "Wallet manager not found");
    
    auto walletsList = walletManager->getWalletsInfo().keys();
    if (!walletsList.contains(walletName)) {
        m_lastError = tr("Wallet %1 not found").arg(walletName);
        finishWithError(5, m_lastError);
        return false;
    }
    
    m_walletInfo = walletManager->getWalletInfo(walletName);
    
    // Wallet address - use user value if provided, otherwise add default
    QString walletAddress = effective.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    if (walletAddress.isEmpty()) {
        walletAddress = m_walletInfo.walletInfo.value(network).address;
        if (walletAddress.isEmpty()) {
            m_lastError = tr("Wallet address not found");
            finishWithError(6, m_lastError);
            return false;
        }
        effective.insert(Dap::KeysParam::WALLET_ADDRESS, walletAddress);
    }
    
    // Store in context
    m_context.walletAddress = walletAddress.toStdString();
    m_context.needsSign = !m_walletInfo.isNodeWallet;
    if (!m_walletInfo.isNodeWallet) {
        m_context.walletPath = m_walletInfo.path.toStdString();
    }

    m_context.effectiveParams = Dap::toParamMap(effective);
    return true;
}

bool QueuedWriteProcessor::enrichFeeData(DapDataManager* dm)
{
    QVariantMap effective = Dap::toVariantMap(m_context.effectiveParams);
    QString network = effective.value(Dap::KeysParam::NETWORK_NAME).toString();
    
    auto feeManager = dm->getFeeManager();
    Q_ASSERT_X(feeManager, "QueuedWriteProcessor", "Fee manager not found");
    
    auto feeInfo = feeManager->getFee(network);
    
    // Fee - use user value if provided, otherwise add default median
    QString fee = effective.value(Dap::KeysParam::FEE).toString();
    if (fee.isEmpty()) {
        fee = feeInfo.validatorFee.value(Dap::FeeKeys::MEDIAN_FEE_DATOSHI);
        if (fee.isEmpty()) {
            m_lastError = tr("Fee not found");
            finishWithError(7, m_lastError);
            return false;
        }
        if(fee == "0" || fee == "0.0") {
            fee = QString::fromStdString(Dap::Coin("0.05").toDatoshiString());
        }
    } else {
        // Convert user-provided fee to datoshi
        Dap::Coin coin(fee.toStdString());
        fee = QString::fromStdString(coin.toDatoshiString());
    }
    
    effective.insert(Dap::KeysParam::FEE, fee);

    // Network fee data - runtime, cannot be changed by user
    m_context.feeNet = feeInfo.netFee.value(Dap::FeeKeys::FEE_DATOSHI).toStdString();
    m_context.feeNetAddr = feeInfo.netFee.value(Dap::FeeKeys::FEE_ADDR).toStdString();
    m_context.nativeTicker = feeInfo.validatorFee.value(Dap::FeeKeys::FEE_TICKER).toStdString();

    m_context.effectiveParams = Dap::toParamMap(effective);
    return true;
}

void QueuedWriteProcessor::execute(ResultCallback callback)
{
    if (!m_prepared) {
        m_lastError = tr("Operation not prepared");
        if (callback) {
            callback(ExecutionResult::error(-32603, m_lastError));
        }
        return;
    }
    
    qInfo() << LOG_TAG << "Executing (sending to queue):" << m_commandName;
    
    m_pendingCallback = callback;
    sendToQueue(callback);
}

void QueuedWriteProcessor::sendToQueue(ResultCallback callback)
{
    QPointer<QueuedWriteProcessor> self = this;
    
    auto queueCallback = [self, callback, commandName = m_commandName](const QVariant& result) {
        if(!self) {
            qCritical() << LOG_TAG << "CALLBACK_LOST processor deleted before callback,"
                        << "command:" << commandName
                        << "(onSuccess will NOT be called - response lost!)";
            return;
        }
        
        qInfo() << LOG_TAG << "Queue response received:" << self->m_commandName;
        
        // Call original callbacks
        if (self->m_onSuccess) {
            self->m_onSuccess(result);
        }
        
        // Call new callback
        if (callback) {
            callback(ExecutionResult::ok(result));
        }
        
        emit self->finished();
        self->deleteLater();
    };
    
    DapQueueTransactionChooser::sendTxWithContext(
        m_workerClassName,
        Dap::toVariantMap(m_context.effectiveParams),
        m_context,
        queueCallback
    );
}

void QueuedWriteProcessor::cancel(const QString& reason)
{
    qInfo() << LOG_TAG << "Cancelled:" << m_commandName << "reason:" << reason;
    
    m_lastError = reason.isEmpty() ? tr("Transaction cancelled") : reason;
    
    finishWithError(-32001, m_lastError);
}

void QueuedWriteProcessor::handleUserConfirmation(bool approved)
{
    if (!approved) {
        cancel(tr("User rejected the transaction"));
        return;
    }
    
    qInfo() << LOG_TAG << "User approved:" << m_commandName;
    execute(m_pendingCallback);
}

void QueuedWriteProcessor::finishWithError(int code, const QString& message)
{
    qWarning() << LOG_TAG << "Error:" << code << message;
    
    if (m_onError) {
        m_onError(code, message);
    } else if (m_onSuccess) {
        // Return error as result if no error callback
        QJsonObject errorObj;
        errorObj["error"] = message;
        errorObj["errorCode"] = code;
        errorObj["success"] = false;
        
        QJsonDocument doc;
        doc.setObject(errorObj);
        m_onSuccess(doc.toJson());
    }
    
    if (m_pendingCallback) {
        m_pendingCallback(ExecutionResult::error(code, message));
    }
    
    emit finished();
    deleteLater();
}

QVariantMap QueuedWriteProcessor::uiDisplayData() const
{
    return DapUIFormatterFactory::instance()->format(m_commandName, m_context);
}
