#include "DapTxDexOrderCreate.h"
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxDexOrderCreate] "
#define WARNING qWarning() << "[DapTxDexOrderCreate] "

DapTxDexOrderCreate::DapTxDexOrderCreate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxDexOrderCreate::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    const char *l_net_name = NULL;        //-net
    const char *l_token_sell = NULL;      //-token_sell
    const char *l_token_buy = NULL;       //-token_buy
    const char *l_wallet_addr_str = NULL; //-addr
    const char *l_value_str = NULL;       //-value
    const char *l_rate_str = NULL;        //-rate
    const char *l_fee_str = NULL;         //-fee
    const char *l_url_str = NULL;         //-url
    uint16_t l_port = 0;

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
        return getError("DapTxDexOrderCreate requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxDexOrderCreate requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxDexOrderCreate requires parameter -wallet address");
    if (tokenSell.isEmpty())
        return getError("DapTxDexOrderCreate requires parameter -token_sell");
    if (tokenBuy.isEmpty())
        return getError("DapTxDexOrderCreate requires parameter -token_buy");
    if (amount.isEmpty())
        return getError("DapTxDexOrderCreate requires parameter -amount");
    if (fee.isEmpty())
        return getError("DapTxDexOrderCreate requires parameter -fee");
    if (rate.isEmpty())
        return getError("DapTxDexOrderCreate requires parameter -rate");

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
    std::string tokenSellStd = tokenSell.toUtf8().constData();
    std::string tokenBuyStd = tokenBuy.toUtf8().constData();
    std::string amountStd = amount.toUtf8().constData();
    std::string rateStd = rate.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();

    l_net_name = networkStd.c_str();
    l_token_sell = tokenSellStd.c_str();
    l_token_buy = tokenBuyStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_value_str = amountStd.c_str();
    l_rate_str = rateStd.c_str();
    l_fee_str = feeStd.c_str();
    l_url_str = urlStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object *l_json_obj = dap_chain_tx_compose_xchange_create(l_net_id,
                                                                  l_net_name,
                                                                  l_native_ticker,
                                                                  l_url_str,
                                                                  l_port,
                                                                  NULL,
                                                                  l_token_sell,
                                                                  l_token_buy,
                                                                  l_wallet_addr,
                                                                  l_value_str,
                                                                  l_rate_str,
                                                                  l_fee_str);

    if (!l_json_obj)
    {
        return getError("Failed to create DEX order create transaction");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));
    if (QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

REGISTER_COMMAND_WRITE(DapTxDexOrderCreate, "transaction")
