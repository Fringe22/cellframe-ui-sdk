#include "DapRemoveChainsOrGdbCommand.h"
#include "handlers/Requests/RequestValidator/DapRemoveGDBRequest.h"

DapRemoveChainsOrGdbCommand::DapRemoveChainsOrGdbCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapRemoveChainsOrGdbCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QByteArray resultArray(DapRemoveGDBRequest().requestToNode(args.toMap()).toJsonDocument().toJson());
    QString result(resultArray);

    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, result}});
    return resultDoc.toJson();
}

