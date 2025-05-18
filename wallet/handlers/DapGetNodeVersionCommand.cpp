#include "DapGetNodeVersionCommand.h"
#include "DapPathDefines.h"

#include "handlers/Factory/DapWorkerFactory.h"
#include "handlers/Requests/Response/DapVersionResponse.h"

DapGetNodeVersionCommand::DapGetNodeVersionCommand(const QString &asServicename, QObject *parent, const QString &cliPath)
    : DapAbstractCommand(asServicename, parent, cliPath)
{}

QVariant DapGetNodeVersionCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    QVariantMap paramsMap = args.toMap();

    bool isWeb3 = paramsMap.contains(WEB3_KEY);
    QJsonObject data;
    QJsonObject resultObj;
    QString errorMsg = "";

    if(isWeb3)
    {
        QString nodeVersion = DapVersionResponse().getVersion(paramsMap);
        if(nodeVersion.isEmpty())
            resultObj.insert(ERROR_KEY, "Error. Can't get version of node");

        data.insert("cellframe-wallet", DAP_VERSION);
        data.insert("cellframe-node", nodeVersion);

        resultObj.insert(RESULT_KEY, data);
        addWeb3Result(resultObj, args);
    }
    else
    {
            QString nodeVersion = DapVersionResponse().getVersion(paramsMap);

            if(nodeVersion.isEmpty())
                errorMsg = "Error. Can't get version of node";

            if(!errorMsg.isEmpty())
            {
                data.insert(MESSAGE,QJsonValue(errorMsg));
            }
            else
            {
                data.insert(LAST_VERSION,QJsonValue(nodeVersion));
            }
        

        if(!errorMsg.isEmpty())
            resultObj.insert(ERROR_KEY, errorMsg);
        resultObj.insert(RESULT_KEY, data);
    }

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}
