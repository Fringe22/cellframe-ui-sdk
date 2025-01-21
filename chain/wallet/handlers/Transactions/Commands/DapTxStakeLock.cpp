#include "DapTxStakeLock.h"

DapTxStakeLock::DapTxStakeLock(DapAbstractTransactionCommand *parent)
    : DapAbstractTransactionCommand{parent}
{

}

QByteArray DapTxStakeLock::createTx(QVariant data, QString nodeMode)
{
    QByteArray result /*= sendTx(signedJsonTx, nodeMode)*/;

    return result;
}

QByteArray DapTxStakeLock::preparationJson(QVariant data, QVariant change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
