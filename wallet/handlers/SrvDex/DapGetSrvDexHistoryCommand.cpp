#include "DapGetSrvDexHistoryCommand.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexHistoryRequest.h"

DapGetSrvDexHistoryCommand::DapGetSrvDexHistoryCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetSrvDexHistoryCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = paramsMap.value(Dap::KeysParam::PAIR).toString();
    QString from = paramsMap.value(Dap::KeysParam::FROM).toString();
    QString to = paramsMap.value(Dap::KeysParam::TO).toString();
    QString bucket = paramsMap.value(Dap::KeysParam::BUCKET).toString();
    QString seller = paramsMap.value(Dap::KeysParam::SELLER).toString();
    QString buyer = paramsMap.value(Dap::KeysParam::BUYER).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QString mode = paramsMap.value(Dap::KeysParam::MODE).toString();
    bool includeOrders = paramsMap.value(Dap::KeysParam::INCLUDE_ORDERS).toBool();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::NODE_URL, nodeUrl},
        {Dap::KeysParam::PAIR, pair},
        {Dap::KeysParam::FROM, from},
        {Dap::KeysParam::TO, to},
        {Dap::KeysParam::BUCKET, bucket},
        {Dap::KeysParam::SELLER, seller},
        {Dap::KeysParam::BUYER, buyer},
        {Dap::KeysParam::MODE, mode},
        {Dap::KeysParam::INCLUDE_ORDERS, includeOrders}
    };
    
    auto resultJson = DapSrvDexHistoryRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetSrvDexHistoryCommand get history");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}
