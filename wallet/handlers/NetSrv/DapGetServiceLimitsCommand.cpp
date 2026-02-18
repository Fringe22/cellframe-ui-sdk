#include "DapGetServiceLimitsCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/NetSrv/DapNetSrvGetLimitsRequest.h"
#include "Factory/CommandRegistration.h"

DapGetServiceLimitsCommand::DapGetServiceLimitsCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetServiceLimitsCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    QJsonObject resultObj;
    QJsonObject data;

    auto respond = DapNetSrvGetLimitsRequest(operationContext()).requestToNode(Dap::toParamMap(paramsMap));
    QByteArray byteArray = Dap::toQJsonDocument(respond).toJson();

    QString result(byteArray);

    bool isBadData = false;

    QRegularExpression regularSEC(R"(SEC: (\S+))");
    QRegularExpressionMatch matchSEC = regularSEC.match(result);
    if(matchSEC.hasMatch())
    {
        data.insert("SEC", matchSEC.captured(1));
    }
    else
    {
        isBadData = true;
    }

    QRegularExpression regularBYTES(R"(BYTES: (\S+))");
    QRegularExpressionMatch matchBYTES = regularBYTES.match(result);
    if(matchBYTES.hasMatch())
    {
        data.insert("BYTES", matchBYTES.captured(1));
    }
    else
    {
        isBadData = true;
    }

    if(isBadData)
    {
        resultObj.insert(ERROR_KEY, result);
    }
    else
    {
        resultObj.insert(RESULT_KEY, data);
    }

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetServiceLimitsCommand, "network")
