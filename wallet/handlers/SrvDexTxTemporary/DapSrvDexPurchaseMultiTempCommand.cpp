#include "DapSrvDexPurchaseMultiTempCommand.h"
#include "Requests/RequestValidator/SrvDexTxTemporary/DapSrvDexPurchaseMultiRequest.h"
#include "Transactions/DapTransactionBaseCommand.h"

DapSrvDexPurchaseMultiTempCommand::DapSrvDexPurchaseMultiTempCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapSrvDexPurchaseMultiTempCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString orders = paramsMap.value(Dap::KeysParam::ORDERS).toString();
    QString value = paramsMap.value(Dap::KeysParam::VALUE).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    
    // Optional parameters
    QString unit = paramsMap.value(Dap::KeysParam::UNIT).toString();
    bool createLeftover = paramsMap.value(Dap::KeysParam::LEFTOVER_ENABLED).toBool();
    QString leftoverRate = paramsMap.value(Dap::KeysParam::LEFTOVER_RATE).toString();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::WALLET_NAME, wallet},
        {Dap::KeysParam::ORDERS, orders},
        {Dap::KeysParam::VALUE, value},
        {Dap::KeysParam::FEE, fee},
        {Dap::KeysParam::NODE_URL, nodeUrl},
        {Dap::KeysParam::UNIT, unit},
        {Dap::KeysParam::LEFTOVER_ENABLED, createLeftover},
        {Dap::KeysParam::LEFTOVER_RATE, leftoverRate}
    };
    
    auto resultJson = DapSrvDexPurchaseMultiRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapSrvDexPurchaseMultiTempCommand");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    DapTransactionBaseCommand::resultObjectUpdate(resultObject, paramsMap);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

