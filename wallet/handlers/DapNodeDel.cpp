#include "DapNodeDel.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/Node/DapNodeDelRequest.h"

DapNodeDel::DapNodeDel(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapNodeDel::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObj;

    QByteArray resultArray(DapNodeDelRequest().requestToNode(args.toMap()).toJsonDocument().toJson());
    QString result(resultArray);

    if(!result.isEmpty())
    {
        if(result.contains("deleted"))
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
    addWeb3Result(resultObj, args);

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapNodeDel> reg("DapNodeDel");
