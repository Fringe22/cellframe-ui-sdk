#include "DapTransactionListCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/Response/DapFeeResponse.h"

DapTransactionListCommand::DapTransactionListCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapGetWalletHistoryCommandBase(asServicename, parent, asCliPath)
{
}

QVariant DapTransactionListCommand::respondToClient(const QVariant &args)
{
    QVariantMap params = args.toMap();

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

static DapWorkerAutoRegistrar<DapTransactionListCommand> reg("DapTransactionListCommand");
