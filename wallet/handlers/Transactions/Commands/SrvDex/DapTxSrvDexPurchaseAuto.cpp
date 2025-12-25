#include "DapTxSrvDexPurchaseAuto.h"
#include "dap_chain_tx_compose.h"
#include "Factory/DapWorkerFactory.h"

#define DEBUG qDebug() << "[DapTxSrvDexPurchaseAuto] "
#define WARNING qWarning() << "[DapTxSrvDexPurchaseAuto] "

DapTxSrvDexPurchaseAuto::DapTxSrvDexPurchaseAuto(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSrvDexPurchaseAuto::preparationJson(const QVariant &data, QString &errorMessage)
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
    QString tokenSell = paramsMap.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy = paramsMap.value(Dap::KeysParam::TOKEN_BUY).toString();
    QString amount = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString minRate = paramsMap.value(Dap::KeysParam::MIN_RATE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -wallet address");
    if (tokenSell.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -token_sell");
    if (tokenBuy.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -token_buy");
    if (amount.isEmpty())
        return getError("DapTxSrvDexPurchaseAuto requires parameter -amount");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    // TODO: Implement when compose API for purchase_auto is available
    // Currently srv_dex purchase_auto requires:
    // srv_dex purchase_auto -net <net> -token_sell <ticker> -token_buy <ticker> -w <wallet> -value <value> [-min_rate <r>] [-fee <value>]

    WARNING << "Purchase auto compose API not yet implemented in SDK";
    return getError("Purchase auto compose API not yet implemented");
}













