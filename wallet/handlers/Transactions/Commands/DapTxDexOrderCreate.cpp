#include "DapTxDexOrderCreate.h"
#include "dap_chain_tx_compose.h"
#include "handlers/Factory/DapWarkerFactory.h"

#define DEBUG qDebug() << "[DapTxDexOrderCreate] "
#define WARNING qWarning() << "[DapTxDexOrderCreate] "

DapTxDexOrderCreate::DapTxDexOrderCreate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxDexOrderCreate::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    const char *l_net_name = NULL;      //-net
    const char *l_token_sell = NULL;    //-token_sell
    const char *l_token_buy = NULL;     //-token_buy
    const char *l_wallet_name = NULL;   //-w
    const char *l_wallet_path = NULL;   //-wallet_path
    const char *l_value_str = NULL;     //-value
    const char *l_rate_str = NULL;      //-rate
    const char *l_fee_str = NULL;       //-fee
    const char *l_url_str = NULL;       //-url
    uint16_t l_port = 0;

    QVariantMap paramsMap = data.toMap();
    QString network         = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName      = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath      = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString tokenSell       = paramsMap.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy        = paramsMap.value(Dap::KeysParam::TOKEN_BUY).toString();
    QString amount          = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee             = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString rate            = paramsMap.value(Dap::KeysParam::RATE).toString();
    QString sourceUrl       = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if(sourceUrl.isEmpty()) return getError("DapTxDexOrderCreate requires parameter -sourceUrl");
    if(network.isEmpty()) return getError("DapTxDexOrderCreate requires parameter -network");
    if(walletName.isEmpty()) return getError("DapTxDexOrderCreate requires parameter -walletName");
    if(walletPath.isEmpty()) return getError("DapTxDexOrderCreate requires parameter -walletPath");
    if(tokenSell.isEmpty()) return getError("DapTxDexOrderCreate requires parameter -token_sell");
    if(tokenBuy.isEmpty()) return getError("DapTxDexOrderCreate requires parameter -token_buy");
    if(amount.isEmpty()) return getError("DapTxDexOrderCreate requires parameter -amount");
    if(fee.isEmpty()) return getError("DapTxDexOrderCreate requires parameter -fee");
    if(rate.isEmpty()) return getError("DapTxDexOrderCreate requires parameter -rate");

    QStringList urlList = getUrl(sourceUrl);
    if(urlList.size() == 1) return getError(urlList[0]);
    else if(urlList.isEmpty()) return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string walletNameStd = walletName.toUtf8().constData();
    std::string walletPathStd = walletPath.toUtf8().constData();
    std::string tokenSellStd = tokenSell.toUtf8().constData();
    std::string tokenBuyStd = tokenBuy.toUtf8().constData();
    std::string amountStd = amount.toUtf8().constData();
    std::string rateStd = rate.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();

    l_net_name = networkStd.c_str();
    l_token_sell = tokenSellStd.c_str();
    l_token_buy = tokenBuyStd.c_str();
    l_wallet_name = walletNameStd.c_str();
    l_wallet_path = walletPathStd.c_str();
    l_value_str = amountStd.c_str();
    l_rate_str = rateStd.c_str();
    l_fee_str = feeStd.c_str();
    l_url_str = urlStd.c_str();


    json_object* l_json_obj = dap_tx_create_xchange_compose(l_net_name, l_token_buy, l_token_sell, l_wallet_name, l_wallet_path, NULL, l_value_str, l_rate_str, l_fee_str, l_url_str, l_port);
    QByteArray result(json_object_to_json_string(l_json_obj));
    if(QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

static DapWorkerAutoRegistrar<DapTxDexOrderCreate> reg("DapTxDexOrderCreate");
