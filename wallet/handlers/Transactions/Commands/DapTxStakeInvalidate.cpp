#include "DapTxStakeDelegate.h"

DapTxStakeDelegate::DapTxStakeDelegate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxStakeDelegate::preparationJson(const QVariant& data,  QString& errorMessage)
{
    //
    QJsonObject txJson;
    QJsonDocument doc(txJson);
    return doc.toJson();
}
