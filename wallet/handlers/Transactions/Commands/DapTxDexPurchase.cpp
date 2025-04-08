#include "DapTxDexPurchase.h"

DapTxDexPurchase::DapTxDexPurchase(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxDexPurchase::preparationJson(const QVariant& data,  QString& errorMessage)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
