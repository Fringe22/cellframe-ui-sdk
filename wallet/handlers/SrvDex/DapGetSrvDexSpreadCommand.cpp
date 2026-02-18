#include "DapGetSrvDexSpreadCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexSpreadRequest.h"
#include "DapRequestBoundary.h"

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
    QString currentNodeUrl = nodeUrl();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::NODE_URL, currentNodeUrl},
        {Dap::KeysParam::PAIR, pair},
        {Dap::KeysParam::VERBOSE, verbose}
    };
    
    auto resultJson = DapSrvDexSpreadRequest(operationContext()).requestToNode(Dap::toParamMap(request));
    auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapGetSrvDexSpreadCommand get spread");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, Dap::toQJsonValue(resultStruct.result));

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetSrvDexSpreadCommand, "exchange")
