#include "DapXchangeOrderCreate.h"

const QString DapXchangeOrderCreate::SUCCESS = "success";
const QString DapXchangeOrderCreate::MESSAGE = "message";

DapXchangeOrderCreate::DapXchangeOrderCreate(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapXchangeOrderCreate::respondToClient(const QVariant &args)
{
    qDebug() << "DapXchangeOrderCreate::respondToClient";

    QJsonObject resultObj;

    QString result = cmdList->xchangeOrderCreate(args);
    if(result.contains("Successfully created order"))
    {
        resultObj.insert(SUCCESS,QJsonValue(true));
        resultObj.insert(MESSAGE,QJsonValue("Successfully created order"));
    }
    else
    {
        resultObj.insert(SUCCESS,QJsonValue(false));
        resultObj.insert(MESSAGE,QJsonValue(result));
    }
    return resultObj;
}
