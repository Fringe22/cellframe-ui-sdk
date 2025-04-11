#include "DapTxDexOrderCreate.h"
#include "dap_chain_tx_compose.h"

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

    if(sourceUrl.isEmpty()) return getError("xchange_create requires parameter -sourceUrl");
    if(network.isEmpty()) return getError("xchange_create requires parameter -network");
    if(walletName.isEmpty()) return getError("xchange_create requires parameter -walletName");
    if(walletPath.isEmpty()) return getError("xchange_create requires parameter -walletPath");
    if(tokenSell.isEmpty()) return getError("xchange_create requires parameter -token_sell");
    if(tokenBuy.isEmpty()) return getError("xchange_create requires parameter -token_buy");
    if(amount.isEmpty()) return getError("xchange_create requires parameter -amount");
    if(fee.isEmpty()) return getError("xchange_create requires parameter -fee");
    if(rate.isEmpty()) return getError("xchange_create requires parameter -rate");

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

    std::string tokenSellString = tokenSell.toUtf8().constData();
    const char *lTokenSell = tokenSellString.c_str();

    std::string tokenBuyString = tokenBuy.toUtf8().constData();
    const char *lTokenBuy = tokenBuyString.c_str();

    uint256_t lValue = dap_chain_balance_scan(amount.toUtf8().constData());
    uint256_t lRate = dap_chain_balance_scan(rate.toUtf8().constData());
    uint256_t lFee = dap_chain_balance_scan(fee.toUtf8().constData());

    if (IS_ZERO_256(lValue) || IS_ZERO_256(lRate) || IS_ZERO_256(lFee)) return getError("Invalid parameter value, rate or fee is 0, use required format 1.0e+18 ot in datoshi");

    dap_chain_wallet_t *lWallet = dap_chain_wallet_open(lWalletName, lWalletPath, NULL);
    if(!lWallet) return getError(QString("wallet %1 does not exist").arg(walletName));

    dap_chain_datum_tx_t* l_tx = dap_chain_net_srv_xchange_create_compose(lNetwork, lTokenBuy, lTokenSell, lValue, lRate, lFee, lWallet, lUrl, port);

    json_object * l_json_obj_ret = json_object_new_object();
    dap_chain_net_tx_to_json(l_tx, l_json_obj_ret);
    QByteArray result(json_object_to_json_string(l_json_obj_ret));

    return result;
}
