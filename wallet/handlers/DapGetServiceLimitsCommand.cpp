#include "DapGetServiceLimitsCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/RequestValidator/NetSrv/DapNetSrvGetLimitsRequest.h"

DapGetServiceLimitsCommand::DapGetServiceLimitsCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetServiceLimitsCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    QJsonObject resultObj;
    QJsonObject data;

    auto respond = DapNetSrvGetLimitsRequest().requestToNode(paramsMap);
    QByteArray byteArray = respond.toJsonDocument().toJson();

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

    addWeb3Result(resultObj, args);
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetServiceLimitsCommand> reg("DapGetServiceLimitsCommand");
