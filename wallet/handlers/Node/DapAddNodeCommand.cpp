#include "DapAddNodeCommand.h"
#include "Factory/DapWorkerFactory.h"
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

    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);

    QByteArray resultArray( DapNodeAddRequest().requestToNode(paramsMap).toJsonDocument().toJson());
    QString result(resultArray);
    qDebug() << "[DapAddNodeCommand] result: " << result;
    if(!result.isEmpty())
    {
        if(result.contains("Successfully added"))
        {
            if(isWeb3)
            {
                resultObj.insert(RESULT_KEY, QString("node added"));
            }
            else
            {
                resultObj.insert(RESULT_KEY, QString("successfully"));
            }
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
    addWeb3Result(resultObj, args);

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
