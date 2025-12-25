#include "DapTxSrvDexOrderRemove.h"
#include "Factory/DapWorkerFactory.h"

#define DEBUG qDebug() << "[DapTxSrvDexOrderRemove] "
#define WARNING qWarning() << "[DapTxSrvDexOrderRemove] "

DapTxSrvDexOrderRemove::DapTxSrvDexOrderRemove(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSrvDexOrderRemove::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString orderHash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxSrvDexOrderRemove requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxSrvDexOrderRemove requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSrvDexOrderRemove requires parameter -wallet address");
    if (orderHash.isEmpty())
        return getError("DapTxSrvDexOrderRemove requires parameter -order hash");
    if (fee.isEmpty())
        return getError("DapTxSrvDexOrderRemove requires parameter -fee");

    // TODO: Implement when srv_dex compose API is available
    // Required command: srv_dex order remove -net <net> -order <hash> -w <wallet> -fee <fee>

    WARNING << "SrvDex order remove compose API not yet implemented";
    return getError("SrvDex order remove compose API not yet implemented");
}













