#include "DapGetSrvDexSpreadCommand.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexSpreadRequest.h"

DapGetSrvDexSpreadCommand::DapGetSrvDexSpreadCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetSrvDexSpreadCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = paramsMap.value(Dap::KeysParam::PAIR).toString();
    bool verbose = paramsMap.value(Dap::KeysParam::VERBOSE, false).toBool();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::NODE_URL, nodeUrl},
        {Dap::KeysParam::PAIR, pair},
        {Dap::KeysParam::VERBOSE, verbose}
    };
    
    auto resultJson = DapSrvDexSpreadRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetSrvDexSpreadCommand get spread");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

