#include "DapTxStakeLock.h"
#include "dap_chain_tx_compose.h"
#include "dap_chain_datum_tx.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxStakeLock] "
#define WARNING qWarning() << "[DapTxStakeLock] "

DapTxStakeLock::DapTxStakeLock(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxStakeLock::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    const char *l_net_name = NULL;             //-net
    const char *l_ticker_str = NULL;           //-token
    const char *l_coins_str = NULL;            //-coins  -value
    const char *l_wallet_addr_str = NULL;      //-addr
    const char *l_cert_str = NULL;             //-cert
    const char *l_chain_id_str = NULL;         //-chain_id
    const char *l_time_staking_str = NULL;     //-time_staking
    const char *l_reinvest_percent_str = NULL; //-reinvest
    const char *l_value_fee_str = NULL;        //-fee
    const char *l_url_str = NULL;              //-url

    uint16_t l_port = 0;

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString ticker = paramsMap.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();

    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString timeStaking = paramsMap.value(Dap::KeysParam::TIME_STAKING).toString();
    QString reinvest = paramsMap.value(Dap::KeysParam::REINVEST).toString();

    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QString chain = paramsMap.value(Dap::KeysParam::CHAIN, "main").toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxStakeLock requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxStakeLock requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxStakeLock requires parameter -wallet address");
    if (ticker.isEmpty())
        return getError("DapTxStakeLock requires parameter -ticker");
    if (value.isEmpty())
        return getError("DapTxStakeLock requires parameter -value");
    if (fee.isEmpty())
        return getError("DapTxStakeLock requires parameter -fee");
    if (timeStaking.isEmpty())
        return getError("DapTxStakeLock requires parameter -timeStaking");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string tickerStd = ticker.toUtf8().constData();
    std::string valueStd = value.toUtf8().constData();
    std::string walletAddrStd = walletAddr.toUtf8().constData();
    std::string timeStakingStd = timeStaking.toUtf8().constData();
    std::string reinvestStd = reinvest.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string chainStd = chain.toUtf8().constData();

    l_net_name = networkStd.c_str();
    l_ticker_str = tickerStd.c_str();
    l_coins_str = valueStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_time_staking_str = timeStakingStd.c_str();
    l_reinvest_percent_str = reinvestStd.c_str();
    l_value_fee_str = feeStd.c_str();
    l_url_str = urlStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);
    dap_chain_id_t l_chain_id = m_chainsIdMap.value(network).second;

    json_object *l_json_obj = dap_chain_tx_compose_stake_lock_hold(l_net_id,
                                                                   l_net_name,
                                                                   l_native_ticker,
                                                                   l_url_str,
                                                                   l_port,
                                                                   NULL,
                                                                   l_chain_id,
                                                                   l_ticker_str,
                                                                   l_wallet_addr,
                                                                   l_coins_str,
                                                                   l_time_staking_str,
                                                                   l_cert_str,
                                                                   l_value_fee_str,
                                                                   l_reinvest_percent_str);

    if (!l_json_obj)
    {
        return getError("Failed to create stake lock transaction");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));

    return result;
}

REGISTER_COMMAND_WRITE(DapTxStakeLock, "transaction")
