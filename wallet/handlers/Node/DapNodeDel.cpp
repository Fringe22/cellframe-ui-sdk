#include "DapNodeDel.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/Node/DapNodeDelRequest.h"
#include "Factory/CommandRegistration.h"

DapNodeDel::DapNodeDel(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapNodeDel::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObj;

    QByteArray resultArray(Dap::toQJsonDocument(DapNodeDelRequest(operationContext()).requestToNode(Dap::toParamMap(args.toMap()))).toJson());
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

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapNodeDel, "node")
