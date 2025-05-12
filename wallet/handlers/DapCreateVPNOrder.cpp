#include "DapCreateVPNOrder.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/NetSrv/DapNetSrvOrderCreateRequest.h"

DapCreateVPNOrder::DapCreateVPNOrder(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapCreateVPNOrder::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariant v_res = DapNetSrvOrderCreateRequest().requestToNode(args.toMap());
    QJsonObject resultObject;

    QByteArray resultArray(DapNetSrvOrderCreateRequest().requestToNode(args.toMap()).toJsonDocument().toJson());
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
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc;

    resultDoc.setObject(resultObject);

    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapCreateVPNOrder> reg("DapCreateVPNOrder");
