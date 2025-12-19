#include "DapTxStakeDelegate.h"
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxStakeDelegate] "
#define WARNING qWarning() << "[DapTxStakeDelegate] "

DapTxStakeDelegate::DapTxStakeDelegate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxStakeDelegate::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    /// srv_stake delegate {[-cert <pub_cert_name> | {-pkey <pkey_hash> | -pkey_full <pkey>}-sign_type <sign_type>]
    ///  -value <datoshi> | -order <order_hash>
    ///  {[-tax_addr <wallet_addr_for_tax_collecting>]
    ///   | -cert <priv_cert_name> [-node_addr <for_validator_node>]}}
    ///   -net <net_name> -w <wallet_name> -fee <value>

    const char *l_net_str = NULL;            // -net
    const char *l_wallet_addr_str = NULL;    //-addr
    const char *l_cert_str = NULL;           // -cert
    const char *l_pkey_full_str = NULL;      // -pkey_full
    const char *l_value_str = NULL;          // -value
    const char *l_fee_str = NULL;            // -fee
    const char *l_node_addr_str = NULL;      // -node_addr
    const char *l_order_hash_str = NULL;     // -order
    const char *l_url_str = NULL;            // -url
    const char *l_sovereign_addr_str = NULL; // -tax_addr
    uint16_t l_port = 0;                     // -port

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString cert = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QString nodeAddr = paramsMap.value(Dap::KeysParam::NODE_ADDR).toString();

    QString pathCert = paramsMap.value(Dap::KeysParam::PATH_CERT).toString();

    if (!pathCert.isEmpty())
    {
        cert = pathCert + "/" + cert;
    }

    if (sourceUrl.isEmpty())
        return getError("DapTxStakeDelegate requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxStakeDelegate requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxStakeDelegate requires parameter -wallet address");
    if (cert.isEmpty())
        return getError("DapTxStakeDelegate requires parameter -cert");
    if (value.isEmpty())
        return getError("DapTxStakeDelegate requires parameter -value");
    if (fee.isEmpty())
        return getError("DapTxStakeDelegate requires parameter -fee");
    if (nodeAddr.isEmpty())
        return getError("DapTxStakeDelegate requires parameter -nodeAddr");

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
    std::string certStd = cert.toUtf8().constData();
    std::string valueStd = value.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string nodeAddrStd = nodeAddr.toUtf8().constData();

    l_url_str = urlStd.c_str();
    l_net_str = networkStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_cert_str = certStd.c_str();
    l_value_str = valueStd.c_str();
    l_fee_str = feeStd.c_str();
    l_node_addr_str = nodeAddrStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object *l_json_obj = dap_chain_tx_compose_srv_stake_delegate(l_net_id,
                                                                      l_net_str,
                                                                      l_native_ticker,
                                                                      l_url_str,
                                                                      l_port,
                                                                      NULL,
                                                                      l_wallet_addr,
                                                                      l_cert_str,
                                                                      l_pkey_full_str,
                                                                      l_value_str,
                                                                      l_node_addr_str,
                                                                      l_order_hash_str,
                                                                      l_sovereign_addr_str,
                                                                      l_fee_str);

    if (!l_json_obj)
    {
        return getError("Failed to create stake delegate transaction");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));
    if (QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

REGISTER_COMMAND_WRITE(DapTxStakeDelegate, "transaction")
