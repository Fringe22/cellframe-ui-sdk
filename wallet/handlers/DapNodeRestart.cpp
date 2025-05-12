#include "DapNodeRestart.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/DapExitRequest.h"
#include <dapconfigreader.h>
#include <QFile>

DapNodeRestart::DapNodeRestart(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapNodeRestart::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    DapExitRequest().requestToNode(paramsMap);

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, QString("")}}));
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapNodeRestart> reg("DapNodeRestart");
