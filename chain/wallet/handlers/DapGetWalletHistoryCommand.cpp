#include "DapGetWalletHistoryCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetWalletHistoryCommand::DapGetWalletHistoryCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapGetWalletHistoryCommandBase(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Network array. Format "<network name 1>:<chain 1>:<address 1>/<network name 2>:<chain 2>:<address 2>/..."
/// @return Reply to client.
QVariant DapGetWalletHistoryCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString nodeMode = paramsMap[Dap::CommandParamKeys::NODE_MODE_KEY].toString();
    if(nodeMode.isEmpty()) nodeMode = Dap::NodeMode::LOCAL_MODE;
    QString walletName = paramsMap[Dap::CommandParamKeys::WALLET_NAME_KEY].toString();
    QString networkName = paramsMap[Dap::CommandParamKeys::NETWORK_KEY].toString();
    QString walletAddress = paramsMap[Dap::CommandParamKeys::WALLET_ADDRESS_KEY].toString();
    QJsonObject netFeeObject = paramsMap[Dap::CommandParamKeys::NET_FEE_INFO_KEY].toJsonObject();

    qInfo() << "Get history for wallet: " << walletName << " address: " << walletAddress << " network: " << networkName;
    QJsonArray txHistory;

    auto netInfo = parseNetCommissionInfo(cmdList->getFee(networkName, nodeMode));

    QSet<QString> hashSet;

    {
        QJsonArray arrayQueue = getQueueTransactions(walletName);
        QMap<QString, NetCommissionInfo> comissions;

        if(!arrayQueue.isEmpty())
        {
            for(const QJsonValue &item: qAsConst(arrayQueue))
            {
                QJsonObject itemObject = item.toObject();
                QString net = itemObject[NETWORK_KEY].toString();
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

void DapGetWalletHistoryCommand::transactionFromQueudAdded(const QVariant& args)
{
    QStringList params = args.toStringList();
    /// 0 - network
    /// 1 - wallet
    /// 2 - hash
    ///
    if(params.size() != 3)
    {
        qWarning() << "incorrect number of parameters";
    }

    QString network = params[0];
    QString walletName = params[1];
    QString hash = params[2];
    QPair<QString, bool> newHash = {hash, true};
    if(m_transactionFromQueued.contains(network))
    {
        if(m_transactionFromQueued[network].contains(walletName))
        {
            m_transactionFromQueued[network][walletName] = newHash;

            return;
        }
        else
        {
            m_transactionFromQueued[network].insert(walletName, std::move(newHash));
        }
    }
    else
    {
        QMap<QString, QPair<QString, bool>> newNet;
        newNet.insert(walletName, newHash);
        m_transactionFromQueued.insert(network, std::move(newNet));
    }
}

void DapGetWalletHistoryCommand::mempoolTransactionMoved(const QString& network, const QString& walletName, const QString& hash, const QString& ladgerTs)
{
    if(m_transactionFromQueued.contains(network))
    {
        if(m_transactionFromQueued[network].contains(walletName))
        {
            if(m_transactionFromQueued[network][walletName].first == hash)
            {
                if((ladgerTs.isEmpty() || ladgerTs == "DAP_LEDGER_TX_ALREADY_CACHED")
                    && m_transactionFromQueued[network][walletName].second)
                {
                    emit transactionMoved(QStringList() << network << walletName << hash);
                    m_transactionFromQueued[network][walletName].second = false;
                }
            }
        }
    }
}
