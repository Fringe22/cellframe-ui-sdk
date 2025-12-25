#include "DapTxSrvDexPurchaseMulti.h"
#include "dap_chain_tx_compose.h"
#include "Factory/DapWorkerFactory.h"

#define DEBUG qDebug() << "[DapTxSrvDexPurchaseMulti] "
#define WARNING qWarning() << "[DapTxSrvDexPurchaseMulti] "

DapTxSrvDexPurchaseMulti::DapTxSrvDexPurchaseMulti(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSrvDexPurchaseMulti::preparationJson(const QVariant &data, QString &errorMessage)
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
    QStringList orderHashes = paramsMap.value(Dap::KeysParam::ORDERS).toStringList();
    QString amount = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -wallet address");
    if (orderHashes.isEmpty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -orders");
    if (amount.isEmpty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -amount");
    if (fee.isEmpty())
        return getError("DapTxSrvDexPurchaseMulti requires parameter -fee");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    // TODO: Implement when compose API for purchase_multi is available
    // Currently srv_dex purchase_multi requires:
    // srv_dex purchase_multi -net <net_name> -orders <hash1,hash2,...> -w <wallet> -value <value> -fee <fee>

    WARNING << "Purchase multi compose API not yet implemented in SDK";
    return getError("Purchase multi compose API not yet implemented");
}













