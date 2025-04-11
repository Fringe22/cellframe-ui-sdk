#include "DapTxStakeTake.h"
#include "dap_chain_tx_compose.h"

#define DEBUG qDebug() << "[DapTxStakeTake] "
#define WARNING qWarning() << "[DapTxStakeTake] "

DapTxStakeTake::DapTxStakeTake(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxStakeTake::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName      = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath      = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString hash            = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString fee             = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl       = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QString chain           = paramsMap.value(Dap::KeysParam::CHAIN, "main").toString();

    if(sourceUrl.isEmpty()) return getError("xchange_create requires parameter -sourceUrl");
    if(network.isEmpty()) return getError("xchange_create requires parameter -network");
    if(walletName.isEmpty()) return getError("xchange_create requires parameter -walletName");
    if(walletPath.isEmpty()) return getError("xchange_create requires parameter -walletPath");
    if(hash.isEmpty()) return getError("xchange_create requires parameter -hash");
    if(fee.isEmpty()) return getError("xchange_create requires parameter -fee");

    QStringList urlList = getUrl(sourceUrl);
    if(urlList.size() == 1) return getError(urlList[0]);
    else if(urlList.isEmpty()) return getError("The node url is not specified.");

    int port = urlList[1].toInt();
    QString url = urlList[0];
    std::string urlString = url.toUtf8().constData();
    const char* lUrl = urlString.c_str();

    std::string networkString = network.toUtf8().constData();
    const char *lNetwork = networkString.c_str();

    std::string wNameString = walletName.toUtf8().constData();
    const char *lWalletName = wNameString.c_str();

    std::string wPathString = walletPath.toUtf8().constData();
    const char *lWalletPath = wPathString.c_str();

    std::string chainString = chain.toUtf8().constData();
    const char *lChain = chainString.c_str();

    uint256_t lFee = dap_chain_balance_scan(fee.toUtf8().constData());
    if(IS_ZERO_256(lFee)) return getError(QString("Can't recognize value %1 as a number").arg(fee));

    std::string hashString = hash.toUtf8().constData();
    const char *hashStr = hashString.c_str();
    dap_hash_fast_t	lTxHash;
    if (dap_chain_hash_fast_from_str(hashStr, &lTxHash)) return getError("Error: Invalid transaction hash");

    int	lPrevCondIdx = 0;

    char dataResponse[512];
    snprintf(dataResponse, sizeof(dataResponse),
             "{\"method\": \"ledger\",\"params\": [\"ledger;info;-hash;%s;-net;%s\"],\"id\": \"1\"}",
             hashStr, lNetwork);

    json_object *response = dap_request_command_to_rpc(dataResponse, lNetwork, lUrl, port);
    if (!response) return getError("Error: Failed to get response from remote node.");

    json_object *items = NULL;
    json_object *itemsArray = json_object_array_get_idx(response, 0);
    if (itemsArray) {
        items = json_object_object_get(itemsArray, "ITEMS");
    }
    if (!items) return getError("Error: No items found in response");

    dap_chain_tx_out_cond_t	*lCondTx = NULL;

    int itemsCount = json_object_array_length(items);
    for (int i = 0; i < itemsCount; i++) {
        json_object *item = json_object_array_get_idx(items, i);
        const char *item_type = json_object_get_string(json_object_object_get(item, "item type"));
        if (dap_strcmp(item_type, "OUT COND") == 0) {
            const char *subtype = json_object_get_string(json_object_object_get(item, "subtype"));
            if (!dap_strcmp(subtype, "DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_STAKE_LOCK")) {
                lCondTx = DAP_NEW_Z(dap_chain_tx_out_cond_t);
                lCondTx->header.item_type = TX_ITEM_TYPE_OUT_COND;
                lCondTx->header.value =  dap_chain_balance_scan(json_object_get_string(json_object_object_get(item, "value")));
                lCondTx->header.subtype = DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_STAKE_LOCK;
                lCondTx->header.srv_uid.uint64 = strtoull(json_object_get_string(json_object_object_get(item, "uid")), NULL, 16);
                lCondTx->subtype.srv_stake_lock.time_unlock =  dap_time_from_str_rfc822(json_object_get_string(json_object_object_get(item, "time_unlock")));
                break;
            }
        }
    }
    if (!lCondTx) return getError("Error: No transaction output condition found");

    json_object *spentOuts = json_object_object_get(response, "all OUTs yet unspent");
    const char *spentOutsValue = json_object_get_string(spentOuts);
    if (spentOutsValue && dap_strcmp(spentOutsValue, "yes") != 0) return getError("Error: Transaction output item already used");

    json_object *responseHeaderArray = json_object_array_get_idx(response, 0);
    if(!responseHeaderArray) return getError("Error: Failed to get items array from response");

    json_object *tokenTickerObj = json_object_object_get(responseHeaderArray, "token ticker");
    if(!tokenTickerObj) return getError("Error: Token ticker not found in response");

    const char* lTickerStr = json_object_get_string(tokenTickerObj);

    char lDelegatedTickerStr[DAP_CHAIN_TICKER_SIZE_MAX] = {};
    dap_chain_datum_token_get_delegated_ticker(lDelegatedTickerStr, lTickerStr);

    uint256_t lEmissionRate = dap_chain_coins_to_balance("0.001");

    uint256_t lValueDelegated = {};

    if (IS_ZERO_256(lEmissionRate) || MULT_256_COIN(lCondTx->header.value, lEmissionRate, &lValueDelegated) ||
        IS_ZERO_256(lValueDelegated))
    {
        return getError("Error: Invalid coins format");
    }

    dap_chain_wallet_t *lWallet = dap_chain_wallet_open(lWalletName, lWalletPath, NULL);
    if(!lWallet) return getError(QString("Can't open wallet %1").arg(walletName));

    dap_enc_key_t* lOwnerKey = dap_chain_wallet_get_key(lWallet, 0);
    if(!lOwnerKey)
    {
        dap_chain_wallet_close(lWallet);
        return getError("Error: Owner key not found");
    }

    if (lCondTx->subtype.srv_stake_lock.time_unlock > dap_time_now())
    {
        dap_chain_wallet_close(lWallet);
        dap_enc_key_delete(lOwnerKey);
        return getError("Error: Not enough time has passed for unlocking");
    }

    dap_chain_datum_tx_t *l_tx = dap_stake_unlock_datum_create_compose(lNetwork, lOwnerKey, &lTxHash, lPrevCondIdx,
                                                                       lTickerStr, lCondTx->header.value, lFee,
                                                                       lDelegatedTickerStr, lValueDelegated, lUrl, port);

    json_object * l_json_obj_ret = json_object_new_object();
    dap_chain_net_tx_to_json(l_tx, l_json_obj_ret);
    QByteArray result(json_object_to_json_string(l_json_obj_ret));

    dap_chain_datum_tx_delete(l_tx);
    dap_enc_key_delete(lOwnerKey);
    dap_chain_wallet_close(lWallet);

    return result;
}
