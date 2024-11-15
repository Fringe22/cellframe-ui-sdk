#include "DapXchangeOrderPurchase.h"

const QString DapXchangeOrderPurchase::SUCCESS = "success";
const QString DapXchangeOrderPurchase::MESSAGE = "message";

DapXchangeOrderPurchase::DapXchangeOrderPurchase(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapXchangeOrderPurchase::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObj;

    QVariant v_result = cmdList->xchangeOrderPurchase(args);

    // if string
    QString result = v_result.toString();
    if(result.contains("Exchange transaction has done"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Exchange transaction has done"));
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

void DapXchangeOrderPurchase::replyFromService()
{
    DapRpcServiceReply *reply = static_cast<DapRpcServiceReply *>(sender());
    QVariant replyVariant = reply->response().toJsonValue().toVariant();

    QJsonDocument replyDoc = QJsonDocument::fromJson(replyVariant.toByteArray());
    QJsonObject replyObj = replyDoc.object();
    QJsonObject resultObj = replyObj[RESULT_KEY].toObject();

    emit serviceResponded(resultObj);
}
