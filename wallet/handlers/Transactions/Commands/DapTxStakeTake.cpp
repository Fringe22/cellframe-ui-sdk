#include "DapTxStakeTake.h"
#include "dap_chain_tx_compose.h"

#define DEBUG qDebug() << "[DapTxStakeTake] "
#define WARNING qWarning() << "[DapTxStakeTake] "

DapTxStakeTake::DapTxStakeTake(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxStakeTake::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName      = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath      = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString hash            = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString fee             = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl       = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QString chain           = paramsMap.value(Dap::KeysParam::CHAIN, "main").toString();

    if(sourceUrl.isEmpty()) return getError("xchange_create requires parameter -sourceUrl");
    if(network.isEmpty()) return getError("xchange_create requires parameter -network");
    if(walletName.isEmpty()) return getError("xchange_create requires parameter -walletName");
    if(walletPath.isEmpty()) return getError("xchange_create requires parameter -walletPath");
    if(hash.isEmpty()) return getError("xchange_create requires parameter -hash");
    if(fee.isEmpty()) return getError("xchange_create requires parameter -fee");

    QByteArray result;

    return result;
}
