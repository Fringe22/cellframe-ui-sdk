#include "DapRemoveChainsOrGdbCommand.h"
#include "RequestValidator/Remove/DapRemoveChainsRequest.h"
#include "RequestValidator/Remove/DapRemoveGDBRequest.h"
#include "Factory/CommandRegistration.h"

DapRemoveChainsOrGdbCommand::DapRemoveChainsOrGdbCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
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
        QByteArray resultChainArray(DapRemoveChainsRequest(operationContext()).requestToNode(paramsMap).toJsonDocument().toJson());
        result = QString(resultChainArray);
    }
    else if(flag == "gdb")
    {
        QByteArray resultGDBArray(DapRemoveGDBRequest(operationContext()).requestToNode(paramsMap).toJsonDocument().toJson());
        result = QString(resultGDBArray);
    }
    else
    {
        QByteArray resultGDBArray(DapRemoveGDBRequest(operationContext()).requestToNode(paramsMap).toJsonDocument().toJson());
        result = QString(resultGDBArray);

        QByteArray resultChainArray(DapRemoveChainsRequest(operationContext()).requestToNode(paramsMap).toJsonDocument().toJson());
        result += QString(resultChainArray);
    }

    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, result}});
    return resultDoc.toJson();
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapRemoveChainsOrGdbCommand, "general")
