#include "DapGetWalletHistoryCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/Response/DapFeeResponse.h"

DapGetWalletHistoryCommand::DapGetWalletHistoryCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapGetWalletHistoryCommandBase(asServicename, parent, asCliPath)
{
}

QVariant DapGetWalletHistoryCommand::respondToClient(const QVariant &args)
{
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

void DapGetWalletHistoryCommand::queueDataUpdate(const QVariant &data)
{
    m_queueObject = data.value<QMap<QString,QJsonArray>>();
    emit queuedUpdated();
}

QJsonArray DapGetWalletHistoryCommand::getQueueTransactions(const QString& walletAddress)
{
    if(m_queueObject.contains(walletAddress))
    {
        return m_queueObject.value(walletAddress);
    }
    return QJsonArray();
}

void DapGetWalletHistoryCommand::transactionFromQueudAdded(const QVariant& args)
{

    auto paramsMap = args.toMap();
    /// wallet
    /// hash
    ///

    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QPair<QString, bool> newHash = {hash, true};
    if(m_transactionFromQueued.contains(walletAddr))
    {
        m_transactionFromQueued[walletAddr] = newHash;
        return;
    }
    else
    {
        m_transactionFromQueued.insert(walletAddr, std::move(newHash));
    }
}

void DapGetWalletHistoryCommand::mempoolTransactionMoved(const QString& walletAddr, const QString& hash, const QString& ladgerTs)
{
    if(m_transactionFromQueued.contains(walletAddr))
    {
        if(m_transactionFromQueued[walletAddr].first == hash)
        {
            if((ladgerTs.isEmpty() || ladgerTs == "DAP_LEDGER_TX_ALREADY_CACHED")
                && m_transactionFromQueued[walletAddr].second)
            {
                qDebug() << "[Queue] [DapGetWalletHistoryCommand] reomove queue head." << walletAddr;
                QVariantMap request = {
                    {Dap::KeysParam::ADDR, walletAddr}
                   ,{Dap::KeysParam::TX_HASH, hash}
                };
                emit transactionMoved(request);
                m_transactionFromQueued[walletAddr].second = false;
            }
        }
    }
}

static DapWorkerAutoRegistrar<DapGetWalletHistoryCommand> reg("DapGetWalletHistoryCommand");
