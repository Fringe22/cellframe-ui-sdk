#include "DapGetSrvDexSlippageCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexSlippageRequest.h"
#include "DapRequestBoundary.h"

DapGetSrvDexSlippageCommand::DapGetSrvDexSlippageCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetSrvDexSlippageCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = paramsMap.value(Dap::KeysParam::PAIR).toString();
    QString value = paramsMap.value(Dap::KeysParam::VALUE).toString();
    QString side = paramsMap.value(Dap::KeysParam::SIDE).toString();
    QString unit = paramsMap.value(Dap::KeysParam::UNIT).toString();
    QString currentNodeUrl = nodeUrl();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::NODE_URL, currentNodeUrl},
        {Dap::KeysParam::PAIR, pair},
        {Dap::KeysParam::VALUE, value},
        {Dap::KeysParam::SIDE, side},
        {Dap::KeysParam::UNIT, unit}
    };
    
    auto resultJson = DapSrvDexSlippageRequest(operationContext()).requestToNode(Dap::toParamMap(request));
    auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapGetSrvDexSlippageCommand get slippage");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, Dap::toQJsonValue(resultStruct.result));

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetSrvDexSlippageCommand, "exchange")
