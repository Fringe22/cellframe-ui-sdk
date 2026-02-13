#include "DapGetSrvDexVolumeCommand.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexVolumeRequest.h"

DapGetSrvDexVolumeCommand::DapGetSrvDexVolumeCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetSrvDexVolumeCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = paramsMap.value(Dap::KeysParam::PAIR).toString();
    QString from = paramsMap.value(Dap::KeysParam::FROM).toString();
    QString to = paramsMap.value(Dap::KeysParam::TO).toString();
    QString bucket = paramsMap.value(Dap::KeysParam::BUCKET).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::NODE_URL, nodeUrl},
        {Dap::KeysParam::PAIR, pair},
        {Dap::KeysParam::FROM, from},
        {Dap::KeysParam::TO, to},
        {Dap::KeysParam::BUCKET, bucket}
    };
    
    auto resultJson = DapSrvDexVolumeRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetSrvDexVolumeCommand get volume");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

