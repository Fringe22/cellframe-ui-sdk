#include "DapTxVote.h"

DapTxVote::DapTxVote(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxVote::preparationJson(const QVariant& data,  QString& errorMessage)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
