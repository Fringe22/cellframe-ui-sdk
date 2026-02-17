#include "DapNetIdCommand.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Net/DapNetworkIdRequest.h"

DapNetIdCommand::DapNetIdCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapNetIdCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap params = args.toMap();
    // Add nodeUrl from operation context for request routing
    params[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto respond = DapNetworkIdRequest(operationContext()).requestToNode(params);

    auto respondStruct = DapRequestBase::getJsonResult(respond, "ledger info");

    QJsonObject result;

    auto getError = [&](const QString& message) -> QVariant
    {
        QJsonObject resultObj;
        qDebug() << "[DapNetIdCommand] Error: " << message;
        resultObj.insert(ERROR_KEY, message);
        QJsonDocument resultDoc;
        resultDoc.setObject(resultObj);
        return resultDoc.toJson();
    };

    if(!respondStruct.result.isNull())
    {
        result = respondStruct.result.toArray().first().toObject();
    }

    if(!respondStruct.error.isNull() && !respondStruct.error.toString().isEmpty())
    {
        return getError(respondStruct.error.toString());
    }

    QString id = result.value("id").toString();
    QString network = result.value("network").toString();

    if(id.isEmpty()) return getError("The answer may have changed. The id was not found.");
    if(network.isEmpty()) return getError("The answer may have changed. The network was not found.");

    QJsonDocument resultDoc;
    QJsonObject resultObj;

    if(network.isEmpty() || id.isEmpty())
    {
        resultObj.insert(ERROR_KEY, result);
    }
    else
    {
        QJsonObject data;
        data.insert("network", network);
        data.insert("id", id);
        resultObj.insert(RESULT_KEY, data);
    }
    resultDoc.setObject(resultObj);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapNetIdCommand, "network")
