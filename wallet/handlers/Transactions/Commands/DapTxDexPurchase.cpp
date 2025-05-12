#include "DapTxDexPurchase.h"
#include "dap_chain_tx_compose.h"
#include "handlers/Factory/DapWarkerFactory.h"

#define DEBUG qDebug() << "[DapTxDexPurchase] "
#define WARNING qWarning() << "[DapTxDexPurchase] "

DapTxDexPurchase::DapTxDexPurchase(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

QByteArray DapTxDexPurchase::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };
    const char * l_net_name = NULL;     //-net
    const char * l_wallet_name = NULL;  //-w
    const char * l_order_hash = NULL;   //-order
    const char * l_value = NULL;        //-value
    const char * l_fee = NULL;          //-fee
    const char * l_url_str = NULL;      //-url
    const char * l_wallet_path = NULL;  //-wallet_path
    uint16_t l_port = 0;

    QVariantMap paramsMap = data.toMap();

    QString network         = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName      = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath      = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString hash            = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString amount          = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee             = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl       = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if(sourceUrl.isEmpty()) return getError("DapTxDexPurchase requires parameter -sourceUrl");
    if(network.isEmpty()) return getError("DapTxDexPurchase requires parameter -network");
    if(walletName.isEmpty()) return getError("DapTxDexPurchase requires parameter -walletName");
    if(walletPath.isEmpty()) return getError("DapTxDexPurchase requires parameter -walletPath");
    if(amount.isEmpty()) return getError("DapTxDexPurchase requires parameter -amount");
    if(fee.isEmpty()) return getError("DapTxDexPurchase requires parameter -fee");
    if(hash.isEmpty()) return getError("DapTxDexPurchase requires parameter -hash");

    QStringList urlList = getUrl(sourceUrl);
    if(urlList.size() == 1) return getError(urlList[0]);
    else if(urlList.isEmpty()) return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string walletNameStd = walletName.toUtf8().constData();
    std::string walletPathStd = walletPath.toUtf8().constData();
    std::string amountStd = amount.toUtf8().constData();
    std::string hashStd = hash.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();

    l_net_name = networkStd.c_str();
    l_wallet_name = walletNameStd.c_str();
    l_order_hash = hashStd.c_str();
    l_value = amountStd.c_str();
    l_fee = feeStd.c_str();
    l_url_str = urlStd.c_str();
    l_wallet_path = walletPathStd.c_str();

    json_object* l_json_obj = dap_tx_create_xchange_purchase_compose(l_net_name, l_order_hash, l_value, l_fee, l_wallet_name, l_wallet_path, NULL, l_url_str, l_port);
    QByteArray result(json_object_to_json_string(l_json_obj));
    if(QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

static DapWorkerAutoRegistrar<DapTxDexPurchase> reg("DapTxDexPurchase");
