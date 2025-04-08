#include "DapTxStakeDelegate.h"

#define DEBUG qDebug() << "[DapTxStakeDelegate] "
#define WARNING qWarning() << "[DapTxStakeDelegate] "

DapTxStakeDelegate::DapTxStakeDelegate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{}

QByteArray DapTxStakeDelegate::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    QString network         = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString cert            = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString value           = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString txHash           = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString walletName      = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath      = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();

    QString fee             = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl       = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if(sourceUrl.isEmpty())     return getError("xchange_create requires parameter -sourceUrl");
    if(network.isEmpty())       return getError("xchange_create requires parameter -network");
    if(walletName.isEmpty())    return getError("xchange_create requires parameter -walletName");
    if(walletPath.isEmpty())    return getError("xchange_create requires parameter -walletPath");
    if(cert.isEmpty())          return getError("xchange_create requires parameter -cert");
    if(value.isEmpty())         return getError("xchange_create requires parameter -value");
    if(fee.isEmpty())           return getError("xchange_create requires parameter -fee");

    uint16_t port;
    QString url;

    QString errorUrl = parseUrl(sourceUrl, url, port);
    if(!errorUrl.isEmpty())
    {
        return getError("An unspecified url format");
    }
    std::string urlString = url.toUtf8().constData();
    const char* lUrl = urlString.c_str();

    std::string networkString = network.toUtf8().constData();
    const char *lNetwork = networkString.c_str();

    std::string wNameString = walletName.toUtf8().constData();
    const char *lWalletName = wNameString.c_str();

    std::string wPathString = walletPath.toUtf8().constData();
    const char *lWalletPath = wPathString.c_str();

    std::string wCertString = cert.toUtf8().constData();
    const char *lCertStr = wCertString.c_str();

    std::string txHashString = txHash.toUtf8().constData();
    const char *txHashStr = txHashString.c_str();

    dap_hash_fast_t lTxHash = {};
    if(!txHash.isEmpty())
    {
        dap_chain_hash_fast_from_str(txHashStr, &lTxHash);
    }
    else
    {
        // dap_chain_addr_t lSigningAddr;
        // if (!cert.isEmpty())
        // {
        //     dap_cert_t *lCert = dap_cert_find_by_name(lCertStr);
        //     if (!lCert) return getError("Specified certificate not found.");

        //     if (!lCert->enc_key->priv_key_data || l_cert->enc_key->priv_key_data_size == 0) {
        //         printf("It is not possible to invalidate a stake using a public key.\n");
        //         return -5;
        //     }
        //     if (dap_chain_addr_fill_from_key(&l_signing_addr, l_cert->enc_key, s_get_net_id(l_net_str))) {
        //         printf("Specified certificate is wrong\n");
        //         return -6;
        //     }
        // }
        // const char *l_addr_str = dap_chain_addr_to_str_static(&l_signing_addr);

        // char data[512];
        // snprintf(data, sizeof(data),
        //          "{\"method\": \"srv_stake\",\"params\": [\"srv_stake;list;keys;-net;%s\"],\"id\": \"1\"}", l_net_str);
        // json_object *l_json_coins = dap_request_command_to_rpc(data, l_net_str, l_url_str, l_port);
        // if (!l_json_coins) {
        //     printf("Error: Failed to retrieve coins from ledger\n");
        //     return -4;
        // }

        // int items_count = json_object_array_length(l_json_coins);
        // bool found = false;
        // for (int i = 0; i < items_count; i++) {
        //     json_object *item = json_object_array_get_idx(l_json_coins, i);
        //     const char *node_addr_str = json_object_get_string(json_object_object_get(item, "node_addr"));
        //     if (node_addr_str && !dap_strcmp(l_addr_str, node_addr_str)) {
        //         const char *tx_hash_str = json_object_get_string(json_object_object_get(item, "tx_hash"));
        //         if (dap_chain_hash_fast_from_str(tx_hash_str, &l_tx_hash)) {
        //             printf("Invalid transaction hash format\n");
        //             json_object_put(l_json_coins);
        //             return -8;
        //         }
        //         found = true;
        //         break;
        //     }
        // }
        // json_object_put(l_json_coins);
        // if (!found) {
        //     printf("Specified address is not delegated nor this delegating is approved. Try to invalidate with tx hash instead\n");
        //     return -9;
        // }
    }


    // dap_chain_wallet_t *lWallet = dap_chain_wallet_open(lWalletName, lWalletPath, NULL);
    // if(!lWallet) return getError(QString("Can't open wallet %1").arg(walletName));

    // dap_enc_key_t *lEncKey = dap_chain_wallet_get_key(lWallet, 0);
    // dap_chain_datum_tx_t* l_tx = dap_stake_tx_invalidate_compose(lNetwork, &l_tx_hash, l_fee, l_enc_key, lUrl, port);

    // json_object * l_json_obj_ret = json_object_new_object();
    // dap_chain_net_tx_to_json(l_tx, l_json_obj_ret);
    // QByteArray result(json_object_to_json_string(l_json_obj_ret));

    // dap_chain_datum_tx_delete(l_tx);
    // dap_chain_wallet_close(lWallet);
    // dap_enc_key_delete(lEncKey);

    // return result;
    return QByteArray();
}
