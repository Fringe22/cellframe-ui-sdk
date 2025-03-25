#include "DapTxDexOrderRemove.h"

DapTxDexOrderRemove::DapTxDexOrderRemove(DapAbstractTransactionCommand *parent)
    : DapAbstractTransactionCommand{parent}
{

}

QByteArray DapTxDexOrderRemove::createTx(const QVariant &data, const QString &nodeMode)
{
    QByteArray result /*= sendTx(signedJsonTx, nodeMode)*/;

    return result;
}

QByteArray DapTxDexOrderRemove::preparationJson(const QVariant &data, const QVariant &change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
