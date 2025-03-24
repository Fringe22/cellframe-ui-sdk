#include "DapTxStakeDelegate.h"

DapTxStakeDelegate::DapTxStakeDelegate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxStakeDelegate::preparationJson(const QVariant &data, const QVariant &change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
