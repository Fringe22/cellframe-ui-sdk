#include "DapXchangeOrderRemoveTempCommand.h"
#include "Requests/RequestValidator/Xchange/DapXchangeOrederRemoveRequest.h"
#include "Helpers/CommandKeys.h"
#include "Transactions/DapTransactionBaseCommand.h"
#include <QJsonObject>
#include <QJsonDocument>

DapXchangeOrderRemoveTempCommand::DapXchangeOrderRemoveTempCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapXchangeOrderRemoveTempCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto paramsMap = args.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString wallet = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::WALLET_NAME, wallet},
        {Dap::KeysParam::TX_HASH, hash},
        {Dap::KeysParam::FEE, fee},
        {Dap::KeysParam::NODE_URL, nodeUrl}
    };
    
    auto resultJson = DapXchangeOrederRemoveRequest().requestToNode(request);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapXchangeOrderRemoveTempCommand");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);
    DapTransactionBaseCommand::resultObjectUpdate(resultObject, paramsMap);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

