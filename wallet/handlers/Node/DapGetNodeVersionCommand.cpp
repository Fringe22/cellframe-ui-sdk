#include "DapGetNodeVersionCommand.h"

#include "Response/DapVersionResponse.h"
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"

DapGetNodeVersionCommand::DapGetNodeVersionCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{}

QVariant DapGetNodeVersionCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    QJsonObject data;
    QJsonObject resultObj;
    QString errorMsg = "";

    QString nodeVersion = QString::fromStdString(DapVersionResponse().getVersion(Dap::toParamMap(paramsMap)));

    if(nodeVersion.isEmpty())
        errorMsg = "Error. Can't get version of node";

    if(!errorMsg.isEmpty())
    {
        data.insert(MESSAGE, QJsonValue(errorMsg));
    }
    else
    {
        data.insert(LAST_VERSION, QJsonValue(nodeVersion));
    }

    if(!errorMsg.isEmpty())
        resultObj.insert(ERROR_KEY, errorMsg);
    resultObj.insert(RESULT_KEY, data);

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetNodeVersionCommand, "node")
