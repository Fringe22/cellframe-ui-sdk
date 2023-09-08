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

    QString result = cmdList->xchangeOrderRemove(args);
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
