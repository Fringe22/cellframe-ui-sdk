#include "DapXchangeOrderRemove.h"

const QString DapXchangeOrderRemove::SUCCESS = "success";
const QString DapXchangeOrderRemove::MESSAGE = "message";

DapXchangeOrderRemove::DapXchangeOrderRemove(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapXchangeOrderRemove::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QJsonObject resultObj;

    QVariant v_result = cmdList->xchangeOrderRemove(args);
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
    if(result.contains("successfully created"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Order successfully created"));
    }
    else
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(result));
    }
    return resultObj;
}
