#include "DapTxCond.h"

DapTxCond::DapTxCond(DapAbstractTransactionCommand *parent)
    : DapAbstractTransactionCommand{parent}
{

}

QByteArray DapTxCond::createTx(const QVariant &data, const QString &nodeMode)
{
    QByteArray result /*= sendTx(signedJsonTx, nodeMode)*/;

    return result;
}

QByteArray DapTxCond::preparationJson(const QVariant &data, const QVariant &change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
