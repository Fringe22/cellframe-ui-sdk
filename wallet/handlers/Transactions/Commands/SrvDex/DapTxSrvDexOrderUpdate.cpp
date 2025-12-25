#include "DapTxSrvDexOrderUpdate.h"
#include "dap_chain_tx_compose.h"
#include "Factory/DapWorkerFactory.h"

#define DEBUG qDebug() << "[DapTxSrvDexOrderUpdate] "
#define WARNING qWarning() << "[DapTxSrvDexOrderUpdate] "

DapTxSrvDexOrderUpdate::DapTxSrvDexOrderUpdate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSrvDexOrderUpdate::preparationJson(const QVariant &data, QString &errorMessage)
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
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -wallet address");
    if (orderHash.isEmpty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -order hash");
    if (value.isEmpty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -value");
    if (fee.isEmpty())
        return getError("DapTxSrvDexOrderUpdate requires parameter -fee");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    uint16_t l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    // TODO: Implement when compose API for order update is available
    // Currently srv_dex order update requires:
    // srv_dex order update -net <net_name> -order <root_hash> -w <wallet> -value <value> -fee <fee>
    
    WARNING << "Order update compose API not yet implemented in SDK";
    return getError("Order update compose API not yet implemented");
}













