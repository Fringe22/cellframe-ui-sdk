#include "DapTxStakeInvalidate.h"
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxStakeInvalidate] "
#define WARNING qWarning() << "[DapTxStakeInvalidate] "

DapTxStakeInvalidate::DapTxStakeInvalidate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

// QString net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
// QString hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
// QString waletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
// QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();

QByteArray DapTxStakeInvalidate::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    const char *l_net_str = NULL;         //-net
    const char *l_wallet_addr_str = NULL; //-addr
    const char *l_cert_str = NULL;        //-cert
    const char *l_fee_str = NULL;         //-fee
    const char *l_tx_hash_str = NULL;     //-tx
    const char *l_url_str = NULL;         //-url
    const char *l_port_str = NULL;        //-port
    uint16_t l_port = 0;

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString txHash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxStakeInvalidate requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxStakeInvalidate requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxStakeInvalidate requires parameter -wallet address");
    if (txHash.isEmpty())
        return getError("DapTxStakeInvalidate requires parameter -txHash");
    if (fee.isEmpty())
        return getError("DapTxStakeInvalidate requires parameter -fee");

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
    std::string txHashStd = txHash.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();

    l_url_str = urlStd.c_str();
    l_net_str = networkStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_tx_hash_str = txHashStd.c_str();
    l_fee_str = feeStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object *l_json_obj = dap_chain_tx_compose_srv_stake_invalidate(l_net_id,
                                                                        l_net_str,
                                                                        l_native_ticker,
                                                                        l_url_str,
                                                                        l_port,
                                                                        NULL,
                                                                        l_tx_hash_str,
                                                                        l_wallet_addr,
                                                                        l_cert_str,
                                                                        l_fee_str);

    if (!l_json_obj)
    {
        return getError("Failed to create stake invalidate transaction");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));
    if (QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

REGISTER_COMMAND_WRITE(DapTxStakeInvalidate, "transaction")
