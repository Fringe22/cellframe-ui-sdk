#include "DapTxStakeTake.h"

DapTxStakeTake::DapTxStakeTake(DapAbstractTransactionCommand *parent)
    : DapAbstractTransactionCommand{parent}
{

}

QByteArray DapTxStakeTake::createTx(QVariant data, QString nodeMode)
{
    QByteArray result /*= sendTx(signedJsonTx, nodeMode)*/;

    return result;
}

QByteArray DapTxStakeTake::preparationJson(QVariant data, QVariant change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
