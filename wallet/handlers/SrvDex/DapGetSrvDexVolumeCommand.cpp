#include "DapGetSrvDexVolumeCommand.h"
#include "Factory/CommandRegistration.h"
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
    QString currentNodeUrl = nodeUrl();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::NODE_URL, currentNodeUrl},
        {Dap::KeysParam::PAIR, pair},
        {Dap::KeysParam::FROM, from},
        {Dap::KeysParam::TO, to},
        {Dap::KeysParam::BUCKET, bucket}
    };
    
    auto resultJson = DapSrvDexVolumeRequest(operationContext()).requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetSrvDexVolumeCommand get volume");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetSrvDexVolumeCommand, "exchange")
