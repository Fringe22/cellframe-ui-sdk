#include "DapTransactionProcessor.h"
#include "DapCoin.h"
#include "Transactions/DapTransactionBaseCommand.h"
#include "DataManager/DapDataManager.h"
#include "handlers/Core/SessionRegistry.h"

#define DEBUG qDebug() << "[DapTransactionProcessor] "
#define WARNING qWarning() << "[DapTransactionProcessor] "

DapTransactionProcessor::DapTransactionProcessor(QObject* parent)
    : QObject(parent)
    , m_isProcessing(false)
{
}

DapTransactionProcessor::~DapTransactionProcessor()
{
}

QVariant DapTransactionProcessor::getErrorTransaction(const QVariantMap& paramsMap, const QString &error, 
                                                       int errorNumber, const OperationContext& ctx)
{
    QJsonObject resultObject;
    resultObject.insert(Dap::JsonKeys::ERROR_KEY, error);
    QJsonObject infoObject;
    infoObject.insert(Dap::JsonKeys::SUCCESS, false);
    infoObject.insert("message", error);
    infoObject.insert(Dap::JsonKeys::NUMBER_ERROR, errorNumber);
    infoObject.insert(Dap::KeysParam::WALLET_ADDRESS, paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString());
    DapTransactionBaseCommand::resultObjectUpdate(infoObject, ctx, paramsMap);

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, infoObject);
    DEBUG << "The transaction has not been sent!";
    DEBUG << "message: " << error;

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

bool DapTransactionProcessor::updateTransactionData(DapDataManager *dataManager)
{
    Q_ASSERT_X(dataManager, "DapTransactionProcessor", "Data manager not found");
    
    // Start with bootstrap params, build effective params
    QVariantMap effective = m_userParams;
    
    // Read required params
    QString walletName = effective.value(Dap::KeysParam::WALLET_NAME).toString();
    if(walletName.isEmpty())
    {
        QString error = QString("Wallet name is empty");
        QVariant rcvData = getErrorTransaction(m_userParams, error, 2, m_opContext);
        finishProcess(rcvData);
        return false;
    }

    QString network = effective.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        QString error = QString("Network is empty");
        QVariant rcvData = getErrorTransaction(m_userParams, error, 3, m_opContext);
        finishProcess(rcvData);
        return false;
    }

    // Validate network
    {
        auto networkManager = dataManager->getNetworkManager();
        Q_ASSERT_X(networkManager, "DapTransactionProcessor", "Network manager not found");

        QStringList netList = networkManager->getNetworkList();
        if(!netList.contains(network))
        {
            QString error = QString("Network %1 not found").arg(network);
            QVariant rcvData = getErrorTransaction(m_userParams, error, 4, m_opContext);
            finishProcess(rcvData);
            return false;
        }
    }

    // Enrich wallet data
    {
        auto walletManager = dataManager->getWalletManager();
        Q_ASSERT_X(walletManager, "DapTransactionProcessor", "Wallet manager not found");

        auto walletsList = walletManager->getWalletsInfo().keys();

        if(!walletsList.contains(walletName))
        {
            QString error = QString("Wallet %1 not found").arg(walletName);
            QVariant rcvData = getErrorTransaction(m_userParams, error, 5, m_opContext);
            finishProcess(rcvData);
            return false;
        }
        auto walletInfo = walletManager->getWalletInfo(walletName);

        // Wallet address - use user value if provided, otherwise add default
        QString walletAddress = effective.value(Dap::KeysParam::WALLET_ADDRESS).toString();
        if(walletAddress.isEmpty())
        {
            walletAddress = walletInfo.walletInfo.value(network).address;
            if(walletAddress.isEmpty())
            {
                QString error = "Wallet address not found";
                QVariant rcvData = getErrorTransaction(m_userParams, error, 6, m_opContext);
                finishProcess(rcvData);
                return false;
            }
            effective.insert(Dap::KeysParam::WALLET_ADDRESS, walletAddress);
        }
        
        // Store wallet address in context (used as queue key and by composer)
        m_opContext.walletAddress = walletAddress;
        
        // Service flags (affect execution logic, not tx params)
        // These go ONLY in context, NOT in effectiveParams
        m_opContext.needsSign = !walletInfo.isNodeWallet;
        if(!walletInfo.isNodeWallet)
        {
            m_opContext.walletPath = walletInfo.path;
        }
    }
    
    // Enrich fee data
    {
        auto feeManager = dataManager->getFeeManager();
        Q_ASSERT_X(feeManager, "DapTransactionProcessor", "Fee manager not found");
        auto feeInfo = feeManager->getFee(network);
        
        // Fee - use user value if provided, otherwise add default median
        QString fee = effective.value(Dap::KeysParam::FEE).toString();
        if(fee.isEmpty())
        {
            fee = feeInfo.validatorFee.value(Dap::FeeKeys::MEDIAN_FEE_DATOSHI);
            if(fee.isEmpty())
            {
                QString error = "Fee not found";
                QVariant rcvData = getErrorTransaction(m_userParams, error, 7, m_opContext);
                finishProcess(rcvData);
                return false;
            }
            if(fee == "0" || fee == "0.0")
            {
                fee = Dap::Coin("0.05").toDatoshiString();
            }
        }
        else
        {
            // Convert user-provided fee to datoshi
            Dap::Coin coin(fee);
            fee = coin.toDatoshiString();
        }
        
        // Validator fee - user can adjust this, stored in effectiveParams
        effective.insert(Dap::KeysParam::FEE, fee);
        
        // Network fee data - runtime params, cannot be changed by user
        // Stored in context, not in effectiveParams
        m_opContext.feeNet = feeInfo.netFee.value(Dap::FeeKeys::FEE_DATOSHI);
        m_opContext.feeNetAddr = feeInfo.netFee.value(Dap::FeeKeys::FEE_ADDR);
        
        // Native ticker - service data for UI display, stored in context
        m_opContext.nativeTicker = feeInfo.validatorFee.value(Dap::FeeKeys::FEE_TICKER);
    }
    
    // Routing context (how to send command, not part of tx params)
    // Fill from dataManager's nodeConfig if not already set
    if (m_opContext.nodeUrl.isEmpty()) {
        m_opContext.nodeUrl = dataManager->nodeConfig().nodeUrl;
    }
    if (m_opContext.nodeMode.isEmpty()) {
        m_opContext.nodeMode = dataManager->nodeConfig().nodeMode;
    }
    if (m_opContext.dataPath.isEmpty()) {
        m_opContext.dataPath = dataManager->getDataPath();
    }
    
    // Store effective params in context (for persistence and execution)
    m_opContext.effectiveParams = effective;
    
    // Also update m_currentParams for backward compatibility (UI uses this)
    m_currentParams = effective;
    
    DEBUG << "Effective params prepared:"
          << "walletAddress=" << effective.value(Dap::KeysParam::WALLET_ADDRESS).toString()
          << "fee=" << effective.value(Dap::KeysParam::FEE).toString();
    
    return true;
}

QVariantMap DapTransactionProcessor::enrichedParams() const
{
    // Return effective params from operation context
    // These are already prepared by updateTransactionData()
    if (!m_opContext.effectiveParams.isEmpty()) {
        return m_opContext.effectiveParams;
    }
    
    // Fallback to m_currentParams for backward compatibility
    if (!m_currentParams.isEmpty()) {
        return m_currentParams;
    }
    
    // Last resort: return bootstrap params
    return m_userParams;
}

bool DapTransactionProcessor::validateTsdUsage(DapDataManager* dataManager, DapTransactionProcessor* processor)
{
    Q_ASSERT_X(dataManager, "DapTransactionProcessor", "Data manager not found");
    Q_ASSERT_X(processor, "DapTransactionProcessor", "Processor not found");

    auto walletManager = dataManager->getWalletManager();
    Q_ASSERT_X(walletManager, "DapTransactionProcessor", "Wallet manager not found");

    QString walletName = processor->m_userParams.value(Dap::KeysParam::WALLET_NAME).toString();
    CommonWallet::WalletInfo walletInfo = walletManager->getWalletInfo(walletName);
    bool isNode = walletInfo.isNodeWallet;

    if(processor->m_userParams.contains(Dap::KeysParam::TSD_ARRAY))
    {
        if(isNode && processor->m_commandTx != "DapTxJson")
        {
            QString error = QString("The wallet belongs to node. %1 does not support tsd data yet").arg(processor->m_commandTx);
            QVariant rcvData = getErrorTransaction(processor->m_userParams, error, 8, processor->m_opContext);
            processor->finishProcess(rcvData);
            return false;
        }
    }

    return true;
}

void DapTransactionProcessor::processTransaction(const QString& commandTx,
                                               const QVariantMap& params,
                                               TransactionCallback callback,
                                               bool isNoQueue)
{
    // Store current transaction info
    m_commandTx = commandTx;
    m_userParams = params;              // Store original params (immutable)
    m_currentParams = params;           // Working params (will be enriched)
    m_currentCallback = callback;
    m_isProcessing = true;
    m_isNoQueue = isNoQueue;
    
    // Initialize operation context with command identity
    m_opContext.commandName = commandTx;
    m_opContext.bootstrapParams = params;
}

QString DapTransactionProcessor::getWalletName()
{
    return m_userParams.value(Dap::KeysParam::WALLET_NAME).toString();
}

void DapTransactionProcessor::handleUserConfirmation(bool approved)
{
    if (!approved)
    {
        if(m_currentCallback)
        {
            // user no approved
            QVariant rcvData = getErrorTransaction(m_userParams, QString("The user refused to create a transaction."), 1, m_opContext);
            finishProcess(rcvData);
        }
        return;
    }
    auto callback = [this](const QVariant& rcvData)
    {
        finishProcess(rcvData);
    };
    
    // Use enrichedParams() which merges userParams + opContext
    QVariantMap execParams = enrichedParams();
    
    if(!m_isNoQueue)
    {
        // Use sendTxWithContext - opContext is already enriched by OperationRouter
        DapQueueTransactionChooser::sendTxWithContext(m_commandTx, execParams, m_opContext, callback);
    }
    else
    {
        // Direct execution with context
        // Session MUST exist - if not found it's a bug in the calling code
        auto* session = CommandExecution::SessionRegistry::instance()->findSession(m_opContext.sessionId);
        Q_ASSERT_X(session, "DapTransactionProcessor::confirmByUser", 
                   qPrintable(QString("Session not found for sessionId: %1").arg(m_opContext.sessionId)));
        if (!session) {
            qCritical() << "DapTransactionProcessor: Cannot execute without valid session, sessionId:" << m_opContext.sessionId;
            callback(QVariant::fromValue(QVariantMap{{"error", "No valid session"}}));
            return;
        }
        DapTaskRunner::runWithContext(m_commandTx, execParams, m_opContext, session, callback);
    }
}

QJsonObject DapTransactionProcessor::getBodyObject(const QString &name, const QString &info, const QString &add, bool isCopy)
{
    QJsonObject result;
    if(!name.isEmpty())
    {
        result.insert(NAME_ITEM_KEY, name);
    }
    if(!info.isEmpty())
    {
        result.insert(INFO_ITEM_KEY, info);
    }
    if(!add.isEmpty())
    {
        result.insert(ADDITIONAL_ITEM_KEY, add);
    }
    result.insert(COPY_BUTTON_KEY, isCopy);

    return result;
}

QJsonObject DapTransactionProcessor::getBodyObject(const QString &name, const QStringList &info, const QString &add, bool isCopy)
{
    QJsonObject result;
    if(!name.isEmpty())
    {
        result.insert(NAME_ITEM_KEY, name);
    }
    if(!info.isEmpty())
    {
        QJsonArray infoArray;
        for (const auto& item : info) infoArray.append(item);
        result.insert(INFO_ITEM_KEY, infoArray);
    }
    if(!add.isEmpty())
    {
        result.insert(ADDITIONAL_ITEM_KEY, add);
    }
    result.insert(COPY_BUTTON_KEY, isCopy);

    return result;
}

void DapTransactionProcessor::finishProcess(const QVariant &rcvData)
{
    if(m_currentCallback)
    {
        m_currentCallback(rcvData);
    }
    emit finished();
}

