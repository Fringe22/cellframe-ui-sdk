#include "DapGetSrvDexOrderBookCommand.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexOrderBookRequest.h"

DapGetSrvDexOrderBookCommand::DapGetSrvDexOrderBookCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetSrvDexOrderBookCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString pair = paramsMap.value(Dap::KeysParam::PAIR).toString();
    int depth = paramsMap.value(Dap::KeysParam::DEPTH, 10).toInt();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::NODE_URL, nodeUrl},
        {Dap::KeysParam::PAIR, pair},
        {Dap::KeysParam::DEPTH, depth}
    };
    
    auto resultJson = DapSrvDexOrderBookRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetSrvDexOrderBookCommand get orderbook");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

