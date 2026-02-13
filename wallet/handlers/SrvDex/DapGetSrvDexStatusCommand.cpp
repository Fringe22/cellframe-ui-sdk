#include "DapGetSrvDexStatusCommand.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexStatusRequest.h"

DapGetSrvDexStatusCommand::DapGetSrvDexStatusCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetSrvDexStatusCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = paramsMap.value(Dap::KeysParam::PAIR).toString();
    QString seller = paramsMap.value(Dap::KeysParam::SELLER).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::NODE_URL, nodeUrl},
        {Dap::KeysParam::PAIR, pair},
        {Dap::KeysParam::SELLER, seller}
    };
    
    auto resultJson = DapSrvDexStatusRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetSrvDexStatusCommand get status");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

