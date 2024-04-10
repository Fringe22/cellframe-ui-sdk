#include "DapGetAllWalletHistoryCommand.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapGetAllWalletHistoryCommand::DapGetAllWalletHistoryCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapGetAllWalletHistoryCommandBase(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Network array. Format "<network name 1>:<chain 1>:<address 1>/<network name 2>:<chain 2>:<address 2>/..."
/// @return Reply to client.
QVariant DapGetAllWalletHistoryCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantList params = args.toList();
    qInfo() << "Get history for wallet: " << params[0];
    QJsonArray txHistory;
    QString tempResult;

    QString walletName = params[0].toString();
    bool update = params[1].toBool();
    bool isLastActions = params[2].toBool();

    QSet<QString> hashSet;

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

            txHistory.append(std::move(itemObject));
        }
    }

    QStringList netList = cmdList->getListNetworks();
    for (const QString &net : qAsConst(netList))
    {
        QString walletAddr = "";
        if (!walletName.isEmpty())
        {
            QString request = "";
            auto netInfo = parseNetCommissionInfo(cmdList->getFee(net));

            QString historyResult = getHistory(net, walletName, &walletAddr,  &netInfo,  &hashSet, &txHistory, &request);
            if(!historyResult.isEmpty())
            {
                qWarning() << historyResult;
            }
            tempResult.append(request);

            if(walletAddr.isEmpty())
                continue;

            QString mempoolResult = getMempool(net, walletName, &walletAddr, &netInfo,  &hashSet, &txHistory);
            if(!mempoolResult.isEmpty())
            {
                qWarning() << mempoolResult;
            }
        }
    }

    QJsonObject resultObject;
    resultObject.insert("history", txHistory);
    resultObject.insert("walletName", walletName);
    resultObject.insert("isLastActions", isLastActions);

    if ((tempResult != _lastResult) || update || (hashSet != _lastHashSet))
    {
        _lastResult = tempResult;
        _lastHashSet = hashSet;

        QJsonDocument docResult;
        docResult.setObject(resultObject);

        return docResult.toJson();
    }
    else
        return QVariant(QString("isEqual"));
}
