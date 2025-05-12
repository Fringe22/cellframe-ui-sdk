#include "DapTxJson.h"
#include "handlers/Factory/DapWarkerFactory.h"

#define DEBUG qDebug() << "[DapTxJson] "
#define WARNING qWarning() << "[DapTxJson] "

DapTxJson::DapTxJson(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxJson::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();
    if(!paramsMap.contains(Dap::KeysParam::JSON)) return getError(QString("The json parameter is not specified"));
    QString json = paramsMap.value(Dap::KeysParam::JSON).toString();
    QByteArray result = json.toUtf8();

    return std::move(result);
}

static DapWorkerAutoRegistrar<DapTxJson> reg("DapTxJson");
