#include "DapGetSrvDexOrdersCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexOrdersRequest.h"
#include "DapRequestBoundary.h"

DapGetSrvDexOrdersCommand::DapGetSrvDexOrdersCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetSrvDexOrdersCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = paramsMap.value(Dap::KeysParam::PAIR).toString();
    QString seller = paramsMap.value(Dap::KeysParam::SELLER).toString();
    QString currentNodeUrl = nodeUrl();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::NODE_URL, currentNodeUrl},
        {Dap::KeysParam::PAIR, pair},
        {Dap::KeysParam::SELLER, seller}
    };
    
    auto resultJson = DapSrvDexOrdersRequest(operationContext()).requestToNode(Dap::toParamMap(request));
    auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapGetSrvDexOrdersCommand get orders");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, Dap::toQJsonValue(resultStruct.result));

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetSrvDexOrdersCommand, "exchange")
