#include "DapNetworkGoToCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Net/DapNetGoRequest.h"

#include <QRegularExpression>

const QString DapNetworkGoToCommand::NETWORK_NAME = "name";
const QString DapNetworkGoToCommand::STATE = "state";
const QString DapNetworkGoToCommand::TARGET_STATE = "targetState";

DapNetworkGoToCommand::DapNetworkGoToCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapNetworkGoToCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    auto resultJson = DapNetGoRequest().requestToNode(paramsMap);
    auto resultStruct = DapRequestBase::getJsonResult(resultJson, "DapGetXchangeOrdersList get orders");
    QString network, current, start;
    if(!resultStruct.result.isNull() && resultStruct.result.isArray()
        && resultStruct.result.toArray().first().isObject())
    {
        QJsonObject resultObject = resultStruct.result.toArray().first().toObject();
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

static DapWorkerAutoRegistrar<DapNetworkGoToCommand> reg("DapNetworkGoToCommand");
