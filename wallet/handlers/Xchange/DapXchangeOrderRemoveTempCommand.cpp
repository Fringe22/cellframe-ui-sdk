#include "DapXchangeOrderRemoveTempCommand.h"
#include "Requests/RequestValidator/Xchange/DapXchangeOrederRemoveRequest.h"
#include "Helpers/CommandKeys.h"
#include "Transactions/DapTransactionBaseCommand.h"
#include "DapRequestBoundary.h"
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
    QVariantMap request = {
        {Dap::KeysParam::NETWORK_NAME, network},
        {Dap::KeysParam::WALLET_NAME, wallet},
        {Dap::KeysParam::TX_HASH, hash},
        {Dap::KeysParam::FEE, fee},
        {Dap::KeysParam::NODE_URL, nodeUrl()}
    };
    
    auto resultJson = DapXchangeOrederRemoveRequest(operationContext()).requestToNode(Dap::toParamMap(request));
    auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapXchangeOrderRemoveTempCommand");

    QJsonObject resultObject;
    resultObject.insert(RESULT_KEY, Dap::toQJsonValue(resultStruct.result));
    DapTransactionBaseCommand::resultObjectUpdate(resultObject, operationContext(), paramsMap);

    QJsonDocument resultDoc(resultObject);

    return resultDoc.toJson();
}

