#include "DapGetListNetworksCommand.h"

#include "Factory/CommandRegistration.h"
#include "RequestValidator/Net/DapListNetworksRequest.h"
#include "DapRequestBoundary.h"

DapGetListNetworksCommand::DapGetListNetworksCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetListNetworksCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    // Pass full operation context - Request has access to nodeUrl, nodeMode, etc.
    auto respondResult = DapListNetworksRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));

    auto respond = DapRequestBase::getJsonResult(respondResult.get(), "net list");
    QString errorMsg = QString::fromStdString(respond.error);
    if(!errorMsg.isEmpty())
    {
        qWarning() << "Get net list. Error:" << errorMsg;
    }

    // Convert dap_json result to QJsonDocument for Qt-layer processing
    QJsonDocument respondDoc = Dap::toQJsonDocument(respond.result);
    if(respondDoc.isArray() && !respondDoc.array().isEmpty() && respondDoc.array().first().isObject())
    {
        auto networksObject = respondDoc.array()[0].toObject();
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
