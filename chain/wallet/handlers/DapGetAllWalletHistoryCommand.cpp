#include "DapGetAllWalletHistoryCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetAllWalletHistoryCommand::DapGetAllWalletHistoryCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapGetAllWalletHistoryCommandBase(asServicename, parent, asCliPath)
{
    m_isNeedListNetworks = true;
    m_isNeedListWallets = true;
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Network array. Format "<network name 1>:<chain 1>:<address 1>/<network name 2>:<chain 2>:<address 2>/..."
/// @return Reply to client.
QVariant DapGetAllWalletHistoryCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    m_argsCash = args;

    QVariantList params = args.toList();
    qInfo() << "Get history for wallet: " << params[0];
    QJsonArray txHistory;

    QString walletName = params[0].toString();
    bool update = params[1].toBool();
    bool isLastActions = params[2].toBool();

    QSet<QString> hashSet;

    if(isWalletActivated(walletName))
    {
        QJsonArray arrayQueue = getQueueTransactions(walletName);
        QMap<QString, NetCommissionInfo> comissions;

        if(!arrayQueue.isEmpty())
        {
            for(QJsonValue item: arrayQueue)
            {
                QJsonObject itemObject = item.toObject();
                QString net = itemObject[NETWORK_KEY].toString();
                if(!comissions.contains(net))
                {
                    comissions.insert(net,parseNetCommissionInfo(cmdList->getFee(net)));
                }
                itemObject.insert(FEE_NET_KEY, comissions[net].value);
                itemObject.insert(FEE_TOKEN_KEY, comissions[net].tokenName);
                txHistory.append(std::move(itemObject));
            }
        }
    }

    QStringList netList = getListNetworks();
    for (const QString &net : qAsConst(netList))
    {
        QString walletAddr = "";
        if (!walletName.isEmpty())
        {
            auto netInfo = parseNetCommissionInfo(cmdList->getFee(net));

            QString historyResult = getHistory(net, walletName, walletAddr, netInfo,  hashSet, txHistory);
            if(!historyResult.isEmpty())
            {
                qWarning() << "getHistory() Error. " << historyResult;
            }

            if(walletAddr.isEmpty())
                continue;

            QString mempoolResult = getMempool(net, walletName, walletAddr, "", netInfo, hashSet, txHistory);
            if(!mempoolResult.isEmpty())
            {
                qWarning() << "getMempool() Error. " << mempoolResult;
            }
        }
    }

    QJsonObject resultObject;
    resultObject.insert("history", txHistory);
    resultObject.insert("walletName", walletName);
    resultObject.insert("isLastActions", isLastActions);

    QJsonDocument docResult;
    docResult.setObject(resultObject);
    QByteArray result = docResult.toJson();

    if(_lastResult != result || update)
    {
        return result;
    }

    return QVariant(QString("isEqual"));
}


bool DapGetAllWalletHistoryCommand::isWalletActivated(QString wallet)
{
    auto walletsList = getListWallets();
    if(walletsList.contains(wallet))
    {
        if(walletsList[wallet] != "non-Active")
        {
            return true;
        }
    }
    return false;
}
