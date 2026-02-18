#include "DapMempoolListCommand.h"
#include "Response/DapFeeResponse.h"
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"

DapMempoolListCommand::DapMempoolListCommand(const QString &asServicename, QObject *parent)
    : DapGetWalletHistoryCommandBase(asServicename, parent)
{
}

QVariant DapMempoolListCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap params = args.toMap();

    qInfo() << "Get mempool list" << params;

    QJsonDocument resultDoc;
    QJsonObject resultObject;
    QJsonArray txHistory;

    auto net = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    auto addr = params.value(Dap::KeysParam::ADDR).toString();
    auto chain = params.value(Dap::KeysParam::CHAIN).toString();

    QSet<QString> hashSet;
    auto netInfo = parseNetCommissionInfo(DapFeeResponse().getFee(Dap::toParamMap(params)));

    QString mempoolResult = getMempool(net, "", addr, chain, netInfo, hashSet, txHistory, params);

    if(!mempoolResult.isEmpty())
    {
        qWarning() << "Error. " << mempoolResult;
        resultObject.insert(ERROR_KEY, mempoolResult);
    }

    resultObject.insert(RESULT_KEY, txHistory);
    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapMempoolListCommand, "mempool")
