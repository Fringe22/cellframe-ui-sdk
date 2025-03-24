#include "DapTxDexOrderCreate.h"

DapTxDexOrderCreate::DapTxDexOrderCreate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxDexOrderCreate::preparationJson(const QVariant& data, const QVariant& change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
