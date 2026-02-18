#include "DapCreateVPNOrder.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/NetSrv/DapNetSrvOrderCreateRequest.h"

DapCreateVPNOrder::DapCreateVPNOrder(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapCreateVPNOrder::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObject;

    QByteArray resultArray(Dap::toQJsonDocument(DapNetSrvOrderCreateRequest(operationContext()).requestToNode(Dap::toParamMap(args.toMap()))).toJson());
    QString result(resultArray);
    result.replace("\\n", " ");
    result.replace(QRegularExpression("[\\r\\n]+"), " ");

    QJsonObject mainResult;

    if(result.contains("Created order"))
    {
        mainResult.insert("success",QJsonValue(true));
        mainResult.insert("message",QJsonValue("VPN order successfully created"));
        QRegularExpressionMatch match = REGULAR_HASH.match(result);
        if(match.hasMatch())
        {
            mainResult.insert(HASH, QJsonValue(match.captured(1)));
        }
    }
    else
    {
        mainResult.insert("success",QJsonValue(false));
        mainResult.insert("message",QJsonValue(result));
        resultObject.insert(ERROR_KEY, result);
    }
    resultObject.insert(RESULT_KEY, mainResult);

    QJsonDocument resultDoc;

    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapCreateVPNOrder, "vpn")
