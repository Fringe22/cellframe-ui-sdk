#include "DapTxCond.h"
#include "dap_chain_tx_compose.h"
#include "dap_chain_datum_tx.h"
#include "handlers/Factory/DapWarkerFactory.h"

#define DEBUG qDebug() << "[DapTxCond] "
#define WARNING qWarning() << "[DapTxCond] "

DapTxCond::DapTxCond(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxCond::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    const char * l_token_ticker = NULL;     //-token
    const char * l_wallet_str = NULL;       //-w
    const char * l_cert_str = NULL;         //-cert
    const char * l_value_datoshi_str = NULL;//-value
    const char * l_value_fee_str = NULL;    //-fee
    const char * l_net_name = NULL;         //-net
    const char * l_unit_str = NULL;         //-unit
    const char * l_srv_uid_str = NULL;      //-srv_uid
    const char * l_url_str = NULL;          //-url
    const char * l_wallet_path = NULL;      //-wallet_path
    uint16_t l_port = 0;

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token = paramsMap.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString cert = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString unit = paramsMap.value(Dap::KeysParam::UNIT).toString();
    QString srv_uid = paramsMap.value(Dap::KeysParam::SRV_UID).toString();

    QString sourceUrl       = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if(sourceUrl.isEmpty()) return getError("DapTxCond requires parameter -sourceUrl");
    if(network.isEmpty()) return getError("DapTxCond requires parameter -network");
    if(walletName.isEmpty()) return getError("DapTxCond requires parameter -walletName");
    if(walletPath.isEmpty()) return getError("DapTxCond requires parameter -walletPath");
    if(token.isEmpty()) return getError("DapTxCond requires parameter -token");
    if(cert.isEmpty()) return getError("DapTxCond requires parameter -cert");
    if(value.isEmpty()) return getError("DapTxCond requires parameter -value");
    if(fee.isEmpty()) return getError("DapTxCond requires parameter -fee");
    if(unit.isEmpty()) return getError("DapTxCond requires parameter -unit");
    if(srv_uid.isEmpty()) return getError("DapTxCond requires parameter -srv_uid");

    QStringList urlList = getUrl(sourceUrl);
    if(urlList.size() == 1) return getError(urlList[0]);
    else if(urlList.isEmpty()) return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string walletNameStd = walletName.toUtf8().constData();
    std::string walletPathStd = walletPath.toUtf8().constData();
    std::string tokenStd = token.toUtf8().constData();
    std::string certStd = cert.toUtf8().constData();
    std::string valueStd = value.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string unitStd = unit.toUtf8().constData();
    std::string srvUidStd = srv_uid.toUtf8().constData();

    l_token_ticker = tokenStd.c_str();
    l_wallet_str = walletNameStd.c_str();
    l_cert_str = certStd.c_str();
    l_value_datoshi_str = valueStd.c_str();
    l_value_fee_str = feeStd.c_str();
    l_net_name = networkStd.c_str();
    l_unit_str = unitStd.c_str();
    l_srv_uid_str = srvUidStd.c_str();
    l_url_str = urlStd.c_str();
    l_wallet_path = walletPathStd.c_str();

    std::string valuePerUnitMaxStr = "50000000000000";
    const char* l_value_per_unit_max_str = valuePerUnitMaxStr.c_str();

    json_object* l_json_obj = dap_tx_cond_create_compose(l_net_name, l_token_ticker, l_wallet_str, l_wallet_path, NULL, l_cert_str, l_value_datoshi_str, l_value_fee_str, l_unit_str, l_value_per_unit_max_str, l_srv_uid_str, l_url_str, l_port);
    QByteArray result(json_object_to_json_string(l_json_obj));
    if(QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

static DapWorkerAutoRegistrar<DapTxCond> reg("DapTxCond");
