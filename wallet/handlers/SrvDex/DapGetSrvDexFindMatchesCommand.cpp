#include "DapGetSrvDexFindMatchesCommand.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexFindMatchesRequest.h"

DapGetSrvDexFindMatchesCommand::DapGetSrvDexFindMatchesCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetSrvDexFindMatchesCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString orderHash = paramsMap.value(Dap::KeysParam::ORDER_HASH).toString();
    QString walletAddress = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::NODE_URL, nodeUrl},
        {Dap::KeysParam::ORDER_HASH, orderHash},
        {Dap::KeysParam::WALLET_ADDRESS, walletAddress}
    };
    
    auto resultJson = DapSrvDexFindMatchesRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetSrvDexFindMatchesCommand");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}


