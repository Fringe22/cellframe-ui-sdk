#include "DapSrvDexMigrateTempCommand.h"
#include "Requests/RequestValidator/SrvDexTxTemporary/DapSrvDexMigrateRequest.h"
#include "Transactions/DapTransactionBaseCommand.h"

DapSrvDexMigrateTempCommand::DapSrvDexMigrateTempCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapSrvDexMigrateTempCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString from = paramsMap.value(Dap::KeysParam::FROM).toString();
    QString rate = paramsMap.value(Dap::KeysParam::RATE).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::WALLET_NAME, wallet},
        {Dap::KeysParam::FROM, from},
        {Dap::KeysParam::RATE, rate},
        {Dap::KeysParam::FEE, fee},
        {Dap::KeysParam::NODE_URL, nodeUrl}
    };
    
    auto resultJson = DapSrvDexMigrateRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapSrvDexMigrateTempCommand");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    DapTransactionBaseCommand::resultObjectUpdate(resultObject, paramsMap);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

