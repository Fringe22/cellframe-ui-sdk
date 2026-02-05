#include "DapSrvDexPurchaseAutoTempCommand.h"
#include "Requests/RequestValidator/SrvDexTxTemporary/DapSrvDexPurchaseAutoRequest.h"
#include "Transactions/DapTransactionBaseCommand.h"

DapSrvDexPurchaseAutoTempCommand::DapSrvDexPurchaseAutoTempCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapSrvDexPurchaseAutoTempCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString tokenSell = paramsMap.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy = paramsMap.value(Dap::KeysParam::TOKEN_BUY).toString();
    QString value = paramsMap.value(Dap::KeysParam::VALUE).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    
    // Optional parameters
    QString unit = paramsMap.value(Dap::KeysParam::UNIT).toString();
    QString minRate = paramsMap.value(Dap::KeysParam::MIN_RATE).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    bool createLeftover = paramsMap.value(Dap::KeysParam::LEFTOVER_ENABLED).toBool();
    QString leftoverRate = paramsMap.value(Dap::KeysParam::LEFTOVER_RATE).toString();
    bool dryRun = paramsMap.value("DRY_RUN").toBool();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::WALLET_NAME, wallet},
        {Dap::KeysParam::TOKEN_SELL, tokenSell},
        {Dap::KeysParam::TOKEN_BUY, tokenBuy},
        {Dap::KeysParam::VALUE, value},
        {Dap::KeysParam::NODE_URL, nodeUrl},
        {Dap::KeysParam::UNIT, unit},
        {Dap::KeysParam::MIN_RATE, minRate},
        {Dap::KeysParam::FEE, fee},
        {Dap::KeysParam::LEFTOVER_ENABLED, createLeftover},
        {Dap::KeysParam::LEFTOVER_RATE, leftoverRate},
        {"DRY_RUN", dryRun}
    };
    
    auto resultJson = DapSrvDexPurchaseAutoRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapSrvDexPurchaseAutoTempCommand");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    DapTransactionBaseCommand::resultObjectUpdate(resultObject, paramsMap);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

