#include "DapTxCond.h"
#include "dap_chain_tx_compose.h"
#include "dap_chain_datum_tx.h"
#include "Factory/DapWorkerFactory.h"

#define DEBUG qDebug() << "[DapTxCond] "
#define WARNING qWarning() << "[DapTxCond] "

DapTxCond::DapTxCond(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxCond::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    const char *l_token_ticker = NULL;      //-token
    const char *l_wallet_addr_str = NULL;   //-addr
    const char *l_cert_str_path = NULL;     //-cert
    const char *l_cert_str = NULL;          //-cert
    const char *l_value_datoshi_str = NULL; //-value
    const char *l_value_fee_str = NULL;     //-fee
    const char *l_net_name = NULL;          //-net
    const char *l_unit_str = NULL;          //-unit
    const char *l_srv_uid_str = NULL;       //-srv_uid
    const char *l_url_str = NULL;           //-url
    const char *l_pkey_hash_str = NULL;     //-pkeyHash

    uint16_t l_port = 0;

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token = paramsMap.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString cert = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString unit = paramsMap.value(Dap::KeysParam::UNIT).toString();
    QString srv_uid = paramsMap.value(Dap::KeysParam::SRV_UID).toString();
    QString pkeyHash = paramsMap.value(Dap::KeysParam::PKEY_HASH).toString(); 

    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxCond requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxCond requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxCond requires parameter -wallet address");
    if (token.isEmpty())
        return getError("DapTxCond requires parameter -token");
    if (cert.isEmpty() && pkeyHash.isEmpty())
        return getError("DapTxCond requires parameter -cert or -pkeyHash");
    if (value.isEmpty())
        return getError("DapTxCond requires parameter -value");
    if (fee.isEmpty())
        return getError("DapTxCond requires parameter -fee");
    if (unit.isEmpty())
        return getError("DapTxCond requires parameter -unit");
    if (srv_uid.isEmpty())
        return getError("DapTxCond requires parameter -srv_uid");

    DEBUG << "pkeyHash parameter:" << (pkeyHash.isEmpty() ? "NOT PROVIDED (will use cert_str)" : "PROVIDED");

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
    std::string tokenStd = token.toUtf8().constData();
    std::string valueStd = value.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string unitStd = unit.toUtf8().constData();
    std::string srvUidStd = srv_uid.toUtf8().constData();
    std::string pkeyHashStd; // Conditional conversion for optional parameter

    l_token_ticker = tokenStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_value_datoshi_str = valueStd.c_str();
    l_value_fee_str = feeStd.c_str();
    l_net_name = networkStd.c_str();
    l_unit_str = unitStd.c_str();
    l_srv_uid_str = srvUidStd.c_str();
    l_url_str = urlStd.c_str();
    
    // Handle optional pkeyHash parameter
    // Trim whitespace and check if not empty to ensure NULL is passed for invalid values
    if (!pkeyHash.trimmed().isEmpty())
    {
        pkeyHashStd = pkeyHash.trimmed().toUtf8().constData();
        l_pkey_hash_str = pkeyHashStd.c_str();
    }

    // QByteArray keeps C-string alive until SDK call
    QByteArray pkeyHashBytes;
    QByteArray certBytes;
    const char *l_pkey_hash_str = NULL;
    
    if (!pkeyHash.isEmpty()) {
        // Use pkeyHash
        pkeyHashBytes = pkeyHash.toUtf8();
        l_pkey_hash_str = pkeyHashBytes.constData();
        l_cert_str = NULL;
        DEBUG << "Using pkeyHash parameter for tx_cond_create:" << pkeyHash;
    } else if (!cert.isEmpty()) {
        // Use cert (backward compatibility)
        certBytes = cert.toUtf8();
        l_cert_str = certBytes.constData();
        l_pkey_hash_str = NULL;
        DEBUG << "Using cert_str, SDK will extract hash from certificate:" << cert;
    } else {
        // Should not happen due to validation, but safe fallback
        l_cert_str = NULL;
        l_pkey_hash_str = NULL;
    }

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    std::string valuePerUnitMaxStr = "50000000000000";
    const char *l_value_per_unit_max_str = valuePerUnitMaxStr.c_str();

    json_object *l_json_obj = dap_chain_tx_compose_tx_cond_create(l_net_id,
                                                                  l_net_name,
                                                                  l_native_ticker,
                                                                  l_url_str,
                                                                  l_port,
                                                                  l_cert_str_path,
                                                                  l_token_ticker,
                                                                  l_wallet_addr,
                                                                  l_cert_str,
                                                                  l_value_datoshi_str,
                                                                  l_value_fee_str,
                                                                  l_unit_str,
                                                                  l_value_per_unit_max_str,
                                                                  l_srv_uid_str,
                                                                  l_pkey_hash_str);

    if (!l_json_obj)
    {
        return getError("Failed to create conditional transaction");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));
    if (QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}
