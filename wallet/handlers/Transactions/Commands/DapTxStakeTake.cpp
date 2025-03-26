#include "DapTxStakeTake.h"

DapTxStakeTake::DapTxStakeTake(DapAbstractTransactionCommand *parent)
    : DapAbstractTransactionCommand{parent}
{

}

QByteArray DapTxStakeTake::createTx(const QVariant &data, const QString &nodeMode)
{
    QByteArray result /*= sendTx(signedJsonTx, nodeMode)*/;

    return result;
}

QByteArray DapTxStakeTake::preparationJson(const QVariant &data, const QVariant &change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
