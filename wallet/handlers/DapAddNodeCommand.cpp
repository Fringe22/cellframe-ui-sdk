#include "DapAddNodeCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Node/DapNodeAddRequest.h"

DapAddNodeCommand::DapAddNodeCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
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

static DapWorkerAutoRegistrar<DapAddNodeCommand> reg("DapAddNodeCommand");
