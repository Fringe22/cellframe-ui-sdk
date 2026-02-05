#include "DapSrvDexCancelAllBySellerTempCommand.h"
#include "Requests/RequestValidator/SrvDexTxTemporary/DapSrvDexCancelAllBySellerRequest.h"
#include "Transactions/DapTransactionBaseCommand.h"

DapSrvDexCancelAllBySellerTempCommand::DapSrvDexCancelAllBySellerTempCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapSrvDexCancelAllBySellerTempCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString seller = paramsMap.value(Dap::KeysParam::SELLER).toString();
    QString pair = paramsMap.value(Dap::KeysParam::PAIR).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    
    // Optional parameters
    QString limit = paramsMap.value(Dap::KeysParam::LIMIT).toString();
    bool dryRun = paramsMap.value("DRY_RUN").toBool();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::WALLET_NAME, wallet},
        {Dap::KeysParam::SELLER, seller},
        {Dap::KeysParam::PAIR, pair},
        {Dap::KeysParam::FEE, fee},
        {Dap::KeysParam::NODE_URL, nodeUrl},
        {Dap::KeysParam::LIMIT, limit},
        {"DRY_RUN", dryRun}
    };
    
    auto resultJson = DapSrvDexCancelAllBySellerRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapSrvDexCancelAllBySellerTempCommand");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    DapTransactionBaseCommand::resultObjectUpdate(resultObject, paramsMap);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

