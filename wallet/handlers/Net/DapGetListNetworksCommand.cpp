#include "DapGetListNetworksCommand.h"

#include "Factory/CommandRegistration.h"
#include "RequestValidator/Net/DapListNetworksRequest.h"

DapGetListNetworksCommand::DapGetListNetworksCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetListNetworksCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    QVariant respondVar;

    // Pass full operation context - Request has access to nodeUrl, nodeMode, etc.
    respondVar = DapListNetworksRequest(operationContext()).requestToNode(paramsMap);

    auto respond = DapRequestBase::getJsonResult(respondVar,"net list");
    QString errorMsg = DapRequestBase::getError(respond.error);
    if(!errorMsg.isEmpty())
    {
        qWarning() << "Get net list. Error:" << errorMsg;
    }

    if(respond.result.isArray() && respond.result.toArray().first().isObject())
    {
        auto networksObject = respond.result.toArray()[0].toObject();
        QJsonArray resultArr = networksObject["networks"].toArray();

        QJsonDocument resultDoc;
        QJsonObject resultObject;
        resultObject.insert(RESULT_KEY, resultArr);
        resultDoc.setObject(resultObject);

        return resultDoc.toJson();
    }

    return QByteArray();
}

REGISTER_COMMAND_READ(DapGetListNetworksCommand, "network")
