#include "DapRemoveChainsOrGdbCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Remove/DapRemoveChainsRequest.h"
#include "handlers/Requests/RequestValidator/Remove/DapRemoveGDBRequest.h"

DapRemoveChainsOrGdbCommand::DapRemoveChainsOrGdbCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapRemoveChainsOrGdbCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    QString flag = paramsMap.value(Dap::KeysParam::FLAG).toString();
    QString result;
    if(flag == "chains")
    {
        QByteArray resultChainArray(DapRemoveChainsRequest().requestToNode(paramsMap).toJsonDocument().toJson());
        result = QString(resultChainArray);
    }
    else if(flag == "gdb")
    {
        QByteArray resultGDBArray(DapRemoveGDBRequest().requestToNode(paramsMap).toJsonDocument().toJson());
        result = QString(resultGDBArray);
    }
    else
    {
        QByteArray resultGDBArray(DapRemoveGDBRequest().requestToNode(paramsMap).toJsonDocument().toJson());
        result = QString(resultGDBArray);

        QByteArray resultChainArray(DapRemoveChainsRequest().requestToNode(paramsMap).toJsonDocument().toJson());
        result += QString(resultChainArray);
    }

    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, result}});
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapRemoveChainsOrGdbCommand> reg("DapRemoveChainsOrGdbCommand");
