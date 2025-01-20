#include "DapTxDexOrderRemove.h"

DapTxDexOrderRemove::DapTxDexOrderRemove(DapAbstractTransactionCommand *parent)
    : DapAbstractTransactionCommand{parent}
{

}

QByteArray DapTxDexOrderRemove::createTx(QVariant data, QString nodeMode)
{
    QByteArray result /*= sendTx(signedJsonTx, nodeMode)*/;

    return result;
}

QByteArray DapTxDexOrderRemove::preparationJson(QVariant data, QVariant change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
