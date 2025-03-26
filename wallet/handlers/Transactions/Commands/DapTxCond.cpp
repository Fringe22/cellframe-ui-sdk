#include "DapTxCond.h"

DapTxCond::DapTxCond(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxCond::preparationJson(const QVariant &data, const QVariant &change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
