#include "DapTxOrderStaker.h"
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxOrderStaker] "
#define WARNING qWarning() << "[DapTxOrderStaker] "

DapTxOrderStaker::DapTxOrderStaker(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

// auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
// auto fee = paramsMap.value(Dap::KeysParam::FEE).toString();
// auto walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
// auto value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
// auto tax = paramsMap.value(Dap::KeysParam::TAX).toString();

QByteArray DapTxOrderStaker::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    const char *l_value_str = NULL;       //-value
    const char *l_wallet_addr_str = NULL; //-addr
    const char *l_tax_str = NULL;         //-tax
    const char *l_addr_str = NULL;        //-addr
    const char *l_fee_str = NULL;         //-w
    const char *l_url_str = NULL;         //-url
    const char *l_net_str = NULL;         //-net
    uint16_t l_port = 0;

    QVariantMap paramsMap = data.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QString tax = paramsMap.value(Dap::KeysParam::TAX).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxOrderStaker requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxOrderStaker requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxOrderStaker requires parameter -wallet address");
    if (tax.isEmpty())
        return getError("DapTxOrderStaker requires parameter -tax");
    if (value.isEmpty())
        return getError("DapTxOrderStaker requires parameter -value");
    if (fee.isEmpty())
        return getError("DapTxOrderStaker requires parameter -fee");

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
    std::string taxStd = tax.toUtf8().constData();
    std::string valueStd = value.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();

    l_url_str = urlStd.c_str();
    l_net_str = networkStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_tax_str = taxStd.c_str();
    l_value_str = valueStd.c_str();
    l_fee_str = feeStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object *l_json_obj = dap_cli_srv_stake_order_create_staker_compose(l_net_id,
                                                                            l_net_str,
                                                                            l_native_ticker,
                                                                            l_url_str,
                                                                            l_port,
                                                                            NULL,
                                                                            l_value_str,
                                                                            l_fee_str,
                                                                            l_tax_str,
                                                                            l_addr_str,
                                                                            l_wallet_addr);

    if (!l_json_obj)
    {
        return getError("Failed to create order staker transaction");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));
    if (QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

REGISTER_COMMAND_WRITE(DapTxOrderStaker, "transaction")
