#include "DapRemoveChainsOrGdbCommand.h"
#include "DapRequestBoundary.h"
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
        QByteArray resultChainArray(Dap::toQJsonDocument(DapRemoveChainsRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap))).toJson());
        result = QString(resultChainArray);
    }
    else if(flag == "gdb")
    {
        QByteArray resultGDBArray(Dap::toQJsonDocument(DapRemoveGDBRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap))).toJson());
        result = QString(resultGDBArray);
    }
    else
    {
        QByteArray resultGDBArray(Dap::toQJsonDocument(DapRemoveGDBRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap))).toJson());
        result = QString(resultGDBArray);

        QByteArray resultChainArray(Dap::toQJsonDocument(DapRemoveChainsRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap))).toJson());
        result += QString(resultChainArray);
    }

    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, result}});
    return resultDoc.toJson();
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapRemoveChainsOrGdbCommand, "general")
