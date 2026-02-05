#include "DapSrvDexOrderCreateTempCommand.h"
#include "Requests/RequestValidator/SrvDexTxTemporary/DapSrvDexOrderCreateRequest.h"
#include "Transactions/DapTransactionBaseCommand.h"

DapSrvDexOrderCreateTempCommand::DapSrvDexOrderCreateTempCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapSrvDexOrderCreateTempCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString tokenSell = paramsMap.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy = paramsMap.value(Dap::KeysParam::TOKEN_BUY).toString();
    QString value = paramsMap.value(Dap::KeysParam::VALUE).toString();
    QString rate = paramsMap.value(Dap::KeysParam::RATE).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    // Advanced settings (fill policy)
    QString fillPolicy = paramsMap.value(Dap::KeysParam::FILL_POLICY).toString();
    QString minFillValue = paramsMap.value(Dap::KeysParam::MIN_FILL_VALUE).toString();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::WALLET_NAME, wallet},
        {Dap::KeysParam::TOKEN_SELL, tokenSell},
        {Dap::KeysParam::TOKEN_BUY, tokenBuy},
        {Dap::KeysParam::VALUE, value},
        {Dap::KeysParam::RATE, rate},
        {Dap::KeysParam::FEE, fee},
        {Dap::KeysParam::NODE_URL, nodeUrl},
        {Dap::KeysParam::FILL_POLICY, fillPolicy},
        {Dap::KeysParam::MIN_FILL_VALUE, minFillValue}
    };
    
    auto resultJson = DapSrvDexOrderCreateRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapSrvDexOrderCreateTempCommand");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    DapTransactionBaseCommand::resultObjectUpdate(resultObject, paramsMap);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

