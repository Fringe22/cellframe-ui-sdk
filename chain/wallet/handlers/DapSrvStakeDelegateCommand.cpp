#include "DapSrvStakeDelegateCommand.h"

DapSrvStakeDelegateCommand::DapSrvStakeDelegateCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapSrvStakeDelegateCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    auto result = cmdList->srvStakeDelegate(args).toString();
    qDebug() << "[DapSrvStakeDelegateCommand] result: " << result;
    QJsonObject resultObject;

    QJsonObject mainResult;

    if(result.contains(OK_RESULT_TEXT))
    {
        mainResult.insert("success",QJsonValue(true));
        mainResult.insert("message",QJsonValue("VPN order successfully created"));
        QRegularExpressionMatch match = REGULAR_HASH.match(result);
        if(match.hasMatch())
        {
            mainResult.insert("tx_hash", QJsonValue(match.captured(1)));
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
