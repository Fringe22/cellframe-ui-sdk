#include "DapTxStakeLock.h"
#include "dap_chain_tx_compose.h"
#include "dap_chain_datum_tx.h"
#include "handlers/Factory/DapWarkerFactory.h"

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

    const char *l_net_name = NULL;              //-net
    const char *l_ticker_str = NULL;            //-token
    const char *l_coins_str = NULL;             //-coins  -value
    const char *l_wallet_str = NULL;            //-w
    const char *l_cert_str = NULL;
    const char *l_chain_id_str = NULL;          //-chain_id
    const char *l_time_staking_str = NULL;      //-time_staking
    const char *l_reinvest_percent_str = NULL;  //-reinvest
    const char *l_value_fee_str = NULL;         //-fee
    const char *l_url_str = NULL;               //-url
    const char *l_wallet_path = NULL;

    uint16_t l_port = 0;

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

    if(sourceUrl.isEmpty())     return getError("DapTxStakeLock requires parameter -sourceUrl");
    if(network.isEmpty())       return getError("DapTxStakeLock requires parameter -network");
    if(walletName.isEmpty())    return getError("DapTxStakeLock requires parameter -walletName");
    if(walletPath.isEmpty())    return getError("DapTxStakeLock requires parameter -walletPath");
    if(ticker.isEmpty())        return getError("DapTxStakeLock requires parameter -ticker");
    if(value.isEmpty())         return getError("DapTxStakeLock requires parameter -value");
    if(fee.isEmpty())           return getError("DapTxStakeLock requires parameter -fee");
    if(timeStaking.isEmpty())   return getError("DapTxStakeLock requires parameter -timeStaking");

    QStringList urlList = getUrl(sourceUrl);
    if(urlList.size() == 1) return getError(urlList[0]);
    else if(urlList.isEmpty()) return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string tickerStd = ticker.toUtf8().constData();
    std::string valueStd = value.toUtf8().constData();
    std::string walletNameStd = walletName.toUtf8().constData();
    std::string walletPathStd = walletPath.toUtf8().constData();
    std::string timeStakingStd = timeStaking.toUtf8().constData();
    std::string reinvestStd = reinvest.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string chainStd = chain.toUtf8().constData();

    l_net_name = networkStd.c_str();
    l_ticker_str = tickerStd.c_str();
    l_coins_str = valueStd.c_str();
    l_wallet_str = walletNameStd.c_str();
    l_chain_id_str = chainStd.c_str();
    l_time_staking_str = timeStakingStd.c_str();
    l_reinvest_percent_str = reinvestStd.c_str();
    l_value_fee_str = feeStd.c_str();
    l_url_str = urlStd.c_str();
    l_wallet_path = walletPathStd.c_str();


    json_object* l_json_obj = dap_cli_hold_compose(l_net_name, l_chain_id_str, l_ticker_str, l_wallet_str, l_wallet_path, NULL, l_coins_str, l_time_staking_str, l_cert_str, l_value_fee_str, l_reinvest_percent_str, l_url_str, l_port);
    QByteArray result(json_object_to_json_string(l_json_obj));
    if(QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

static DapWorkerAutoRegistrar<DapTxStakeLock> reg("DapTxStakeLock");
