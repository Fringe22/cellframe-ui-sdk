#include "DapMempoolListCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/Response/DapFeeResponse.h"

DapMempoolListCommand::DapMempoolListCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapGetWalletHistoryCommandBase(asServicename, parent, asCliPath)
{
}

QVariant DapMempoolListCommand::respondToClient(const QVariant &args)
{
    QVariantMap params = args.toMap();

    qInfo() << "Get mempool list" << params;

    QJsonDocument resultDoc;
    QJsonObject resultObject;
    QJsonArray txHistory;

    auto net = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto addr = params.value(Dap::KeysParam::ADDR).toString();
    auto chain = params.value(Dap::KeysParam::CHAIN).toString();

    QSet<QString> hashSet;
    auto netInfo = parseNetCommissionInfo(DapFeeResponse().getFee(params));

    QString mempoolResult = getMempool(net, "", addr, chain, netInfo, hashSet, txHistory, params);

    if(!mempoolResult.isEmpty())
    {
        qWarning() << "Error. " << mempoolResult;
        resultObject.insert(ERROR_KEY, mempoolResult);
    }

    resultObject.insert(RESULT_KEY, txHistory);
    addWeb3Result(resultObject, args);
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapMempoolListCommand> reg("DapMempoolListCommand");
