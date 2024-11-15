#include "DapXchangeOrderRemove.h"

const QString DapXchangeOrderRemove::SUCCESS = "success";
const QString DapXchangeOrderRemove::MESSAGE = "message";

DapXchangeOrderRemove::DapXchangeOrderRemove(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapXchangeOrderRemove::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObj;

    // if string
    QString result = cmdList->xchangeOrderRemove(args).toString();
    if(result.contains("successfully removed"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Order successfully removed"));
        QRegularExpressionMatch match = REGULAR_HASH.match(result);
        if(match.hasMatch())
        {
            resultObj.insert(HASH, QJsonValue(match.captured(1)));
        }
    }
    else
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(result));
    }

    QJsonDocument resultDoc(QJsonObject{{RESULT_KEY, resultObj}});
    return resultDoc.toJson();
}

void DapXchangeOrderRemove::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonObject resultObj = replyObj[RESULT_KEY].toObject();

    emit serviceResponded(resultObj);
}
