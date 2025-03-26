#include "DapTxDexPurchase.h"

DapTxDexPurchase::DapTxDexPurchase(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxDexPurchase::preparationJson(const QVariant &data, const QVariant &change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
