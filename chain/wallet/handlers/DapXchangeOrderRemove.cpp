#include "DapXchangeOrderRemove.h"

const QString DapXchangeOrderRemove::SUCCESS = "success";
const QString DapXchangeOrderRemove::MESSAGE = "message";

DapXchangeOrderRemove::DapXchangeOrderRemove(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapXchangeOrderRemove::respondToClient(const QVariant &args)
{
    qDebug() << "DapXchangeOrderRemove::respondToClient";

    QJsonObject resultObj;

    QVariant v_result = cmdList->xchangeOrderRemove(args);

    // if json :
    if(v_result.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        return resultObj;
    }

    // if string :
    QString result = v_result.toString();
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
