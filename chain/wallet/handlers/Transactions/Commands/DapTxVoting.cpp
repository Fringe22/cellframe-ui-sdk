#include "DapTxVoting.h"

DapTxVoting::DapTxVoting(DapAbstractTransactionCommand *parent)
    : DapAbstractTransactionCommand{parent}
{

}

QByteArray DapTxVoting::createTx(QVariant data, QString nodeMode)
{
    QByteArray result /*= sendTx(signedJsonTx, nodeMode)*/;

    return result;
}

QByteArray DapTxVoting::preparationJson(QVariant data, QVariant change)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
