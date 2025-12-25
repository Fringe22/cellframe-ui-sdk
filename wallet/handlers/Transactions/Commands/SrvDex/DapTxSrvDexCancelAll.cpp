#include "DapTxSrvDexCancelAll.h"
#include "dap_chain_tx_compose.h"
#include "Factory/DapWorkerFactory.h"

#define DEBUG qDebug() << "[DapTxSrvDexCancelAll] "
#define WARNING qWarning() << "[DapTxSrvDexCancelAll] "

DapTxSrvDexCancelAll::DapTxSrvDexCancelAll(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSrvDexCancelAll::preparationJson(const QVariant &data, QString &errorMessage)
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
    QString seller = paramsMap.value(Dap::KeysParam::SELLER).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    int limit = paramsMap.value(Dap::KeysParam::LIMIT, -1).toInt();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -wallet address");
    if (seller.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -seller");
    if (fee.isEmpty())
        return getError("DapTxSrvDexCancelAll requires parameter -fee");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    // TODO: Implement when compose API for cancel_all_by_seller is available
    // Currently srv_dex cancel_all_by_seller requires:
    // srv_dex cancel_all_by_seller -net <net_name> -seller <addr> -w <wallet> -fee <fee> [-limit <N>]

    WARNING << "Cancel all by seller compose API not yet implemented in SDK";
    return getError("Cancel all by seller compose API not yet implemented");
}













