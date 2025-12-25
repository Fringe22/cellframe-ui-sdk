#include "DapTxSrvDexOrderCreate.h"
#include "Factory/DapWorkerFactory.h"

#define DEBUG qDebug() << "[DapTxSrvDexOrderCreate] "
#define WARNING qWarning() << "[DapTxSrvDexOrderCreate] "

DapTxSrvDexOrderCreate::DapTxSrvDexOrderCreate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSrvDexOrderCreate::preparationJson(const QVariant &data, QString &errorMessage)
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
    QString rate = paramsMap.value(Dap::KeysParam::RATE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -wallet address");
    if (tokenSell.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -token_sell");
    if (tokenBuy.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -token_buy");
    if (amount.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -amount");
    if (fee.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -fee");
    if (rate.isEmpty())
        return getError("DapTxSrvDexOrderCreate requires parameter -rate");

    // TODO: Implement when srv_dex compose API is available
    // Required command: srv_dex order create -net <net> -token_sell <ticker> -token_buy <ticker> -w <wallet> -value <value> -rate <rate> -fee <fee>

    WARNING << "SrvDex order create compose API not yet implemented";
    return getError("SrvDex order create compose API not yet implemented");
}













