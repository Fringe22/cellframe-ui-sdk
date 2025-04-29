#include "DapTransactionListCommand.h"
#include "handlers/Requests/Response/DapFeeResponse.h"

/// Overloaded constructor.
/// @param asServiceName Service name.
/// @param parent Parent.
/// @details The parent must be either DapRPCSocket or DapRPCLocalServer.
/// @param asCliPath The path to cli nodes.
DapTransactionListCommand::DapTransactionListCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapGetWalletHistoryCommandBase(asServicename, parent, asCliPath)
{
}

/// Send a response to the client.
/// @details Performed on the service side.
/// @param arg1 Network array. Format "<network name 1>:<chain 1>:<address 1>/<network name 2>:<chain 2>:<address 2>/..."
/// @return Reply to client.
QVariant DapTransactionListCommand::respondToClient(const QVariant &args)
{
    QVariantMap params = args.toMap();

    QString nodeMode = DapCommandList::getNodeMode(args);
    qInfo() << "Get transaction list" << params;

    QJsonDocument resultDoc;
    QJsonObject resultObject;
    QJsonArray txHistory;

    QString net = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString addr = params.value(Dap::KeysParam::ADDR).toString();

    QSet<QString> hashSet;
    auto netInfo = parseNetCommissionInfo(DapFeeResponse().getFee(params));

    QString transactionsResult = getHistory(net, "", addr, netInfo, hashSet, txHistory, params);

    if(!transactionsResult.isEmpty())
    {
        qWarning() << "Error. " << transactionsResult;
        resultObject.insert(ERROR_KEY, transactionsResult);
    }

    resultObject.insert(RESULT_KEY, txHistory);
    addWeb3Result(resultObject, args);
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}
