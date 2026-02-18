#include "DapNetworkGoToCommand.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Net/DapNetGoRequest.h"
#include "DapRequestBoundary.h"

#include <QRegularExpression>

const QString DapNetworkGoToCommand::NETWORK_NAME = "name";
const QString DapNetworkGoToCommand::STATE = "state";
const QString DapNetworkGoToCommand::TARGET_STATE = "targetState";

DapNetworkGoToCommand::DapNetworkGoToCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapNetworkGoToCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();
    // Add nodeUrl from operation context for request routing
    paramsMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto resultJson = DapNetGoRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
    auto resultStruct = DapRequestBase::getJsonResult(resultJson.get(), "DapGetXchangeOrdersList get orders");
    QString network, current, start;

    // Convert dap_json result to QJsonDocument for Qt-layer processing
    QJsonDocument resultDoc_ = Dap::toQJsonDocument(resultStruct.result);
    if(resultDoc_.isArray() && !resultDoc_.array().isEmpty()
        && resultDoc_.array().first().isObject())
    {
        QJsonObject resultObject = resultDoc_.array().first().toObject();
        network = resultObject.value("net").toString();
        current = resultObject.value("current").toString();
        start = resultObject.value("to").toString();
    }

    if(network.isEmpty() || current.isEmpty() || start.isEmpty())
    {
        QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, {}}});
        return resultDoc.toJson();
    }

    QJsonObject resultObj{
        {NETWORK_NAME, network},
        {STATE       , current},
        {TARGET_STATE, start}
    };
    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, resultObj}});
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapNetworkGoToCommand, "network")
