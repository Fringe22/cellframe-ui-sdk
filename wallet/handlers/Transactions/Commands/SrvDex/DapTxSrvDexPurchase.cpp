#include "DapTxSrvDexPurchase.h"
#include "Factory/DapWorkerFactory.h"

#define DEBUG qDebug() << "[DapTxSrvDexPurchase] "
#define WARNING qWarning() << "[DapTxSrvDexPurchase] "

DapTxSrvDexPurchase::DapTxSrvDexPurchase(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSrvDexPurchase::preparationJson(const QVariant &data, QString &errorMessage)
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
    QString amount = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxSrvDexPurchase requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxSrvDexPurchase requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSrvDexPurchase requires parameter -wallet address");
    if (orderHash.isEmpty())
        return getError("DapTxSrvDexPurchase requires parameter -order hash");
    if (amount.isEmpty())
        return getError("DapTxSrvDexPurchase requires parameter -amount");
    if (fee.isEmpty())
        return getError("DapTxSrvDexPurchase requires parameter -fee");

    // TODO: Implement when srv_dex compose API is available
    // Required command: srv_dex purchase -net <net> -order <hash> -w <wallet> -value <value> -fee <fee>

    WARNING << "SrvDex purchase compose API not yet implemented";
    return getError("SrvDex purchase compose API not yet implemented");
}













