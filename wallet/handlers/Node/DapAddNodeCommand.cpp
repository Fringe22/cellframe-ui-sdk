#include "DapAddNodeCommand.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Node/DapNodeAddRequest.h"

DapAddNodeCommand::DapAddNodeCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapAddNodeCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObj;
    QVariantMap paramsMap = args.toMap();

    QByteArray resultArray(Dap::toQJsonDocument(DapNodeAddRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap))).toJson());
    QString result(resultArray);
    qDebug() << "[DapAddNodeCommand] result: " << result;
    if(!result.isEmpty())
    {
        if(result.contains("Successfully added"))
        {
            resultObj.insert(RESULT_KEY, QString("successfully"));
        }
        else
        {
            resultObj.insert(ERROR_KEY, result);
        }
    }
    else
    {
        resultObj.insert(ERROR_KEY, QString("Node is offline"));
    }

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

void DapAddNodeCommand::forceStopAllOperations() 
{
    // Stop all node addition operations during shutdown
    qDebug() << "[DapAddNodeCommand] Force stopping all operations due to shutdown";
    
    // Set shutdown flag from base class
    DapAbstractCommand::forceStopAllOperations();
    
    // Additional cleanup specific to node operations if needed
    // For now, just ensure we don't start new operations
}

REGISTER_COMMAND_READ(DapAddNodeCommand, "node")
