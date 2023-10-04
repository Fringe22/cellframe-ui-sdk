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

    QVariant v_result = cmdList->xchangeOrderCreate(args);

    // if json :
    if(v_result.type() == QMetaType::QJsonDocument) {
        qWarning() << "NEED JSON PARSING";
        return resultObj;
    }

    // if string :
    QString result = v_result.toString();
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
