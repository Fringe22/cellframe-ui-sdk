#include "DapGetSrvDexHistoryCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexHistoryRequest.h"
#include "DapRequestBoundary.h"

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
    QString orderHash = paramsMap.value(Dap::KeysParam::ORDER_HASH).toString();
    QString from = paramsMap.value(Dap::KeysParam::FROM).toString();
    QString to = paramsMap.value(Dap::KeysParam::TO).toString();
    QString bucket = paramsMap.value(Dap::KeysParam::BUCKET).toString();
    QString seller = paramsMap.value(Dap::KeysParam::SELLER).toString();
    QString buyer = paramsMap.value(Dap::KeysParam::BUYER).toString();
    QString currentNodeUrl = nodeUrl();
    QString view = paramsMap.value(Dap::KeysParam::VIEW).toString();
    QString type = paramsMap.value(Dap::KeysParam::TYPE).toString();
    QString limit = paramsMap.value(Dap::KeysParam::LIMIT).toString();
    QString offset = paramsMap.value(Dap::KeysParam::OFFSET).toString();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::NODE_URL, currentNodeUrl},
        {Dap::KeysParam::PAIR, pair},
        {Dap::KeysParam::ORDER_HASH, orderHash},
        {Dap::KeysParam::FROM, from},
        {Dap::KeysParam::TO, to},
        {Dap::KeysParam::BUCKET, bucket},
        {Dap::KeysParam::SELLER, seller},
        {Dap::KeysParam::BUYER, buyer},
        {Dap::KeysParam::VIEW, view},
        {Dap::KeysParam::TYPE, type},
        {Dap::KeysParam::LIMIT, limit},
        {Dap::KeysParam::OFFSET, offset}
    };
    
    auto resultJson = DapSrvDexHistoryRequest(operationContext()).requestToNode(Dap::toParamMap(request));
    auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapGetSrvDexHistoryCommand get history");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, Dap::toQJsonValue(resultStruct.result));

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetSrvDexHistoryCommand, "exchange")
