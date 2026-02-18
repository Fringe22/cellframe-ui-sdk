#include "DapTxDexPurchase.h"
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxDexPurchase] "
#define WARNING qWarning() << "[DapTxDexPurchase] "

DapTxDexPurchase::DapTxDexPurchase(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxDexPurchase::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };
    const char *l_net_name = NULL;        //-net
    const char *l_wallet_addr_str = NULL; //-addr
    const char *l_order_hash = NULL;      //-order
    const char *l_value = NULL;           //-value
    const char *l_fee = NULL;             //-fee
    const char *l_url_str = NULL;         //-url

    uint16_t l_port = 0;

    QVariantMap paramsMap = data.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString amount = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = QString::fromStdString(m_opContext.nodeUrl);

    if (sourceUrl.isEmpty())
        return getError("DapTxDexPurchase requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxDexPurchase requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxDexOrderCreate requires parameter -wallet address");
    if (amount.isEmpty())
        return getError("DapTxDexPurchase requires parameter -amount");
    if (fee.isEmpty())
        return getError("DapTxDexPurchase requires parameter -fee");
    if (hash.isEmpty())
        return getError("DapTxDexPurchase requires parameter -hash");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string walletAddrStd = walletAddr.toUtf8().constData();
    std::string amountStd = amount.toUtf8().constData();
    std::string hashStd = hash.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();

    l_net_name = networkStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_order_hash = hashStd.c_str();
    l_value = amountStd.c_str();
    l_fee = feeStd.c_str();
    l_url_str = urlStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    // Old xchange composer removed from SDK, use srv_dex CLI-based commands instead
    // json_object *l_json_obj = dap_chain_tx_compose_xchange_purchase(l_net_id,
    //                                                                 l_net_name,
    //                                                                 l_native_ticker,
    //                                                                 l_url_str,
    //                                                                 l_port,
    //                                                                 NULL,
    //                                                                 l_order_hash,
    //                                                                 l_value,
    //                                                                 l_fee,
    //                                                                 l_wallet_addr);

    Q_UNUSED(l_net_id)
    Q_UNUSED(l_native_ticker)
    Q_UNUSED(l_url_str)
    Q_UNUSED(l_port)
    Q_UNUSED(l_wallet_addr)

    return getError("Xchange purchase composer removed, use srv_dex commands");
}

REGISTER_COMMAND_WRITE(DapTxDexPurchase, "transaction")
