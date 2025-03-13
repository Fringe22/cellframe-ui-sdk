#include "DapTxDexOrderCreate.h"

DapTxDexOrderCreate::DapTxDexOrderCreate(DapAbstractTransactionCommand *parent)
    : DapAbstractTransactionCommand{parent}
{

}

QByteArray DapTxDexOrderCreate::createTx(const QVariant &data, const QString &nodeMode)
{
    QByteArray result /*= sendTx(signedJsonTx, nodeMode)*/;

    return result;
}

QByteArray DapTxDexOrderCreate::preparationJson(const QVariant& data, const QVariant& change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
