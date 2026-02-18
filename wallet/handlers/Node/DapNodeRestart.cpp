#include "DapNodeRestart.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/DapExitRequest.h"
#include <dapconfigreader.h>
#include <QFile>
#include "Factory/CommandRegistration.h"

DapNodeRestart::DapNodeRestart(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapNodeRestart::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    DapExitRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, QString("")}}));
    return resultDoc.toJson();
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapNodeRestart, "node")
