#include "DapTxSrvDexMigrate.h"
#include "dap_chain_tx_compose.h"
#include "Factory/DapWorkerFactory.h"

#define DEBUG qDebug() << "[DapTxSrvDexMigrate] "
#define WARNING qWarning() << "[DapTxSrvDexMigrate] "

DapTxSrvDexMigrate::DapTxSrvDexMigrate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSrvDexMigrate::preparationJson(const QVariant &data, QString &errorMessage)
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
    QString fromTx = paramsMap.value(Dap::KeysParam::FROM).toString();
    QString rate = paramsMap.value(Dap::KeysParam::RATE).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxSrvDexMigrate requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxSrvDexMigrate requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSrvDexMigrate requires parameter -wallet address");
    if (fromTx.isEmpty())
        return getError("DapTxSrvDexMigrate requires parameter -from (old tx hash)");
    if (rate.isEmpty())
        return getError("DapTxSrvDexMigrate requires parameter -rate");
    if (fee.isEmpty())
        return getError("DapTxSrvDexMigrate requires parameter -fee");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    // TODO: Implement when compose API for migrate is available
    // Currently srv_dex migrate requires:
    // srv_dex migrate -net <net_name> -from <tx[:idx]> -rate <RATE> -fee <FEE> -w <wallet>

    WARNING << "Migrate compose API not yet implemented in SDK";
    return getError("Migrate compose API not yet implemented");
}













