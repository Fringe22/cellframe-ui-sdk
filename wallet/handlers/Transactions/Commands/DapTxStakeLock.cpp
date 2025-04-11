#include "DapTxStakeLock.h"
#include "dap_chain_tx_compose.h"
#include "dap_chain_datum_tx.h"

#define DEBUG qDebug() << "[DapTxStakeLock] "
#define WARNING qWarning() << "[DapTxStakeLock] "

DapTxStakeLock::DapTxStakeLock(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxStakeLock::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    QString network         = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString ticker          = paramsMap.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString value           = paramsMap.value(Dap::KeysParam::AMOUNT).toString();

    QString walletName      = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath      = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString timeStaking     = paramsMap.value(Dap::KeysParam::TIME_STAKING).toString();
    QString reinvest        = paramsMap.value(Dap::KeysParam::REINVEST).toString();

    QString fee             = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl       = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QString chain           = paramsMap.value(Dap::KeysParam::CHAIN, "main").toString();

    if(sourceUrl.isEmpty())     return getError("xchange_create requires parameter -sourceUrl");
    if(network.isEmpty())       return getError("xchange_create requires parameter -network");
    if(walletName.isEmpty())    return getError("xchange_create requires parameter -walletName");
    if(walletPath.isEmpty())    return getError("xchange_create requires parameter -walletPath");
    if(ticker.isEmpty())        return getError("xchange_create requires parameter -ticker");
    if(value.isEmpty())         return getError("xchange_create requires parameter -value");
    if(fee.isEmpty())           return getError("xchange_create requires parameter -fee");
    if(timeStaking.isEmpty())   return getError("xchange_create requires parameter -timeStaking");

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

    std::string tickerString = ticker.toUtf8().constData();
    const char *lTicker = tickerString.c_str();

    QString chainId = CHAIN_LIST.value(network).value(chain);
    if(chainId.isEmpty()) return getError(QString("Can't recognize value %1 as a number").arg(network, chain));

    std::string chainIdString = chainId.toUtf8().constData();
    const char *lChainId = chainIdString.c_str();

    char lDelegatedTickerStr[DAP_CHAIN_TICKER_SIZE_MAX] = {};
    {
        char requestData[512];
        snprintf(requestData, sizeof(requestData),
                 "{\"method\": \"ledger\",\"params\": [\"ledger;list;coins;-net;%s\"],\"id\": \"2\"}", lNetwork);
        json_object *lJsonCoins = dap_request_command_to_rpc(requestData, lNetwork, lUrl, port);

        if(!lJsonCoins) return getError("Couldn't get information about tokens.");

        if (!check_token_in_ledger(lJsonCoins, lTicker)) return getError(QString("Error: Invalid token %1").arg(ticker));

        dap_chain_datum_token_get_delegated_ticker(lDelegatedTickerStr, lTicker);
        if (!check_token_in_ledger(lJsonCoins, lDelegatedTickerStr)) return getError("Error: No delegated token found.");

        json_object_put(lJsonCoins);
    }

    std::string timeStakingString = timeStaking.toUtf8().constData();
    const char *timeStakingChar = timeStakingString.c_str();

    if(dap_strlen(timeStakingChar) != 6) return getError("Error: Invalid time staking format.");

    {
        char lTimeStakingMonthStr[3] = {timeStakingChar[2], timeStakingChar[3], 0};
        int lTimeStakingMonth = atoi(lTimeStakingMonthStr);
        if (lTimeStakingMonth < 1 || lTimeStakingMonth > 12)
        {
            return getError("Error: Invalid time staking month.");
        }
    }
    {
        char lTimeStakingDayStr[3] = {timeStakingChar[4], timeStakingChar[5], 0};
        int lTimeStakingDay = atoi(lTimeStakingDayStr);
        if (lTimeStakingDay < 1 || lTimeStakingDay > 31)
        {
            return getError("Error: Invalid time staking day.");
        }
    }

    dap_time_t lTimeStaking = dap_time_from_str_simplified(timeStakingChar);
    if (0 == lTimeStaking) return getError("Error: Invalid time staking.");

    dap_time_t lTimeNow = dap_time_now();
    if (lTimeStaking < lTimeNow) return getError("Error: Time staking is in the past.");

    lTimeStaking -= lTimeNow;

    uint256_t lReinvestPercent = {};
    if(!reinvest.isEmpty())
    {
        std::string reinvestString = reinvest.toUtf8().constData();
        const char *lReinvest = reinvestString.c_str();
        if (compare256(lReinvestPercent, dap_chain_coins_to_balance("100.0")) == 1)
        {
            return getError("Error: Invalid reinvest percentage.");
        }
        if (IS_ZERO_256(lReinvestPercent))
        {
            int lReinvestPercentInt = atoi(lReinvest);
            if (lReinvestPercentInt < 0 || lReinvestPercentInt > 100)
            {
                return getError("Error: Invalid reinvest percentage.");
            }
            lReinvestPercent = dap_chain_uint256_from(lReinvestPercentInt);
            MULT_256_256(lReinvestPercent, GET_256_FROM_64(1000000000000000000ULL), &lReinvestPercent);
        }
    }

    uint256_t lValue = dap_chain_balance_scan(value.toUtf8().constData());
    if(IS_ZERO_256(lValue)) return getError(QString("Can't recognize value %1 as a number").arg(value));

    uint256_t lFee = dap_chain_balance_scan(fee.toUtf8().constData());
    if(IS_ZERO_256(lFee)) return getError(QString("Can't recognize value %1 as a number").arg(fee));

    uint256_t lEmissionRate = dap_chain_coins_to_balance("0.001");

    uint256_t lValueDelegated	= {};
    if (MULT_256_COIN(lValue, lEmissionRate, &lValueDelegated) || IS_ZERO_256(lValueDelegated))
    {
        return getError("Error: Invalid coins format.");
    }

    dap_chain_wallet_t *lWallet = dap_chain_wallet_open(lWalletName, lWalletPath, NULL);
    if(!lWallet) return getError(QString("Can't open wallet %1").arg(walletName));

    dap_chain_addr_t *addrFrom = dap_chain_wallet_get_addr(lWallet, NET_LIST.value(network));
    if(!addrFrom)
    {
        dap_chain_wallet_close(lWallet);
        return getError(QString("Error: Unable to get wallet address for %1").arg(walletName));
    }

    dap_enc_key_t *lKeyFrom = dap_chain_wallet_get_key(lWallet, 0);

    dap_chain_datum_tx_t* l_tx = dap_stake_lock_datum_create_compose(lNetwork, lKeyFrom,
                                                                     lTicker, lValue, lFee,
                                                                     lTimeStaking, lReinvestPercent,
                                                                     lDelegatedTickerStr, lValueDelegated, lChainId, lUrl, port);

    json_object * l_json_obj_ret = json_object_new_object();
    dap_chain_net_tx_to_json(l_tx, l_json_obj_ret);
    QByteArray result(json_object_to_json_string(l_json_obj_ret));

    dap_chain_datum_tx_delete(l_tx);
    dap_chain_wallet_close(lWallet);
    dap_enc_key_delete(lKeyFrom);

    return result;
}
