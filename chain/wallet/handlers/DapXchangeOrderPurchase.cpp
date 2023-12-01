#include "DapXchangeOrderPurchase.h"

const QString DapXchangeOrderPurchase::SUCCESS = "success";
const QString DapXchangeOrderPurchase::MESSAGE = "message";

DapXchangeOrderPurchase::DapXchangeOrderPurchase(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapXchangeOrderPurchase::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObj;

    QVariant v_result = cmdList->xchangeOrderPurchase(args);

    // check is it json
    QJsonDocument jsonResult = QJsonDocument::fromVariant(v_result);
    if(jsonResult.isNull()) return resultObj;
    QJsonObject objResult = jsonResult.object();

    // json
    if(objResult["result"].isObject() || objResult["result"].isArray()) {
        qWarning() << "NEED JSON PARSING";

        return resultObj;
    }

    // string
    QString result = objResult["result"].toString();
    if(result.contains("Exchange transaction has done"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Exchange transaction has done"));
    }
    else
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(result));
    }
    return resultObj;
}
