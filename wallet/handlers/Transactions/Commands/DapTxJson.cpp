#include "DapTxJson.h"

DapTxJson::DapTxJson(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxJson::preparationJson(const QVariant &data, const QVariant &change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
