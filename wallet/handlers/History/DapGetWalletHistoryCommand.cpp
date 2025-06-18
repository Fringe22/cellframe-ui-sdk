#include "DapGetWalletHistoryCommand.h"
#include "Response/DapFeeResponse.h"

DapGetWalletHistoryCommand::DapGetWalletHistoryCommand(const QString &asServicename, QObject *queueController, QObject *parent)
    : DapGetWalletHistoryCommandBase(asServicename)
    , m_queueController(qobject_cast<DapTransactionQueueController*>(queueController))
{
    if(m_queueController)
    {
        connect(this, &DapGetWalletHistoryCommand::transactionMoved, m_queueController, &DapTransactionQueueController::updateInfoTransaction);
    }
}

QVariant DapGetWalletHistoryCommand::respondToClient(const QVariant &args)
{
    // Check if shutting down before starting any operations
    if (isShuttingDown()) {
        qWarning() << "[" << getName() << "] Aborting respondToClient - application is shutting down";
        QJsonObject errorObj;
        errorObj.insert("error", QString("History request aborted - application shutting down"));
        return QJsonDocument(errorObj).toJson();
    }
    
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString nodeMode = paramsMap[Dap::KeysParam::NODE_MODE_KEY].toString();
    if(nodeMode.isEmpty()) nodeMode = Dap::NodeMode::LOCAL_MODE;
    QString walletName = paramsMap[Dap::KeysParam::WALLET_NAME].toString();
    QString networkName = paramsMap[Dap::KeysParam::NETWORK_NAME].toString();
    QString walletAddress = paramsMap[Dap::KeysParam::WALLET_ADDRESS].toString();

    qInfo() << "Get history for wallet: " << walletName << " address: " << walletAddress << " network: " << networkName;
    QJsonArray txHistory;

    auto netInfo = parseNetCommissionInfo(DapFeeResponse().getFee(paramsMap));

    QSet<QString> hashSet;

    {
        QJsonArray arrayQueue = getQueueTransactions(walletAddress);
        QMap<QString, NetCommissionInfo> comissions;

        if(!arrayQueue.isEmpty())
        {
            for(const QJsonValue &item: std::as_const(arrayQueue))
            {
                QJsonObject itemObject = item.toObject();
                QString net = itemObject[Dap::KeysParam::NETWORK_NAME].toString();
                if(networkName != net)
                {
                    continue;
                }
                if(!comissions.contains(net))
                {
                    comissions.insert(net, netInfo);
                }
                itemObject.insert(FEE_NET_KEY, comissions[net].value);
                itemObject.insert(FEE_TOKEN_KEY, comissions[net].tokenName);
                txHistory.append(std::move(itemObject));
            }
        }
    }

    if (!walletName.isEmpty())
    {
        QString historyResult = getHistory(networkName, walletName, walletAddress, netInfo,  hashSet, txHistory, paramsMap);
        if(!historyResult.isEmpty())
        {
            qWarning() << "getHistory() Error. " << historyResult;
        }

        QString mempoolResult = getMempool(networkName, walletName, walletAddress, "", netInfo, hashSet, txHistory, paramsMap);
        if(!mempoolResult.isEmpty())
        {
            qWarning() << "getMempool() Error. " << mempoolResult;
        }
    }

    QJsonObject resultObject;
    resultObject.insert("history", txHistory);
    resultObject.insert(Dap::JsonKeys::WALLET_NAME, walletName);
    resultObject.insert("walletAddr", walletAddress);
    resultObject.insert(Dap::JsonKeys::NETWORK_NAME, networkName);

    QJsonDocument docResult;
    docResult.setObject(resultObject);
    QByteArray result = docResult.toJson();
    return result;
}

QJsonArray DapGetWalletHistoryCommand::getQueueTransactions(const QString& walletAddress)
{
    if(m_queueController)
    {
        return m_queueController->getHistoryInfo(walletAddress);
    }
    return QJsonArray();
}

void DapGetWalletHistoryCommand::mempoolTransactionMoved(const QString& walletAddr, const QString& hash, const QString& ladgerTs)
{
    emit transactionMoved(walletAddr, hash, ladgerTs);
}

void DapGetWalletHistoryCommand::forceStopAllOperations()
{
    qDebug() << "[" << getName() << "] forceStopAllOperations() called - stopping wallet history command";
    
    // Call parent implementation first
    DapGetWalletHistoryCommandBase::forceStopAllOperations();
    
    // Disconnect from queue controller to prevent further signal processing
    if (m_queueController) {
        disconnect(this, &DapGetWalletHistoryCommand::transactionMoved, 
                  m_queueController, &DapTransactionQueueController::updateInfoTransaction);
    }
}
