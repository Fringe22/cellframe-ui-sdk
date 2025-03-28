#include "DapTxVoting.h"

DapTxVoting::DapTxVoting(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxVoting::preparationJson(const QVariant& data,  QString& errorMessage)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
