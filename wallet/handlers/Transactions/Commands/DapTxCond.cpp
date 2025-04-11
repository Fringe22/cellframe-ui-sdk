#include "DapTxCond.h"
#include "dap_chain_tx_compose.h"
#include "dap_chain_datum_tx.h"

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

    if(sourceUrl.isEmpty()) return getError("xchange_create requires parameter -sourceUrl");
    if(network.isEmpty()) return getError("xchange_create requires parameter -network");
    if(walletName.isEmpty()) return getError("xchange_create requires parameter -walletName");
    if(walletPath.isEmpty()) return getError("xchange_create requires parameter -walletPath");
    if(token.isEmpty()) return getError("xchange_create requires parameter -token");
    if(cert.isEmpty()) return getError("xchange_create requires parameter -cert");
    if(value.isEmpty()) return getError("xchange_create requires parameter -value");
    if(fee.isEmpty()) return getError("xchange_create requires parameter -fee");
    if(unit.isEmpty()) return getError("xchange_create requires parameter -unit");
    if(srv_uid.isEmpty()) return getError("xchange_create requires parameter -srv_uid");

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

    std::string wCertString = cert.toUtf8().constData();
    const char *lCert = wCertString.c_str();

    std::string wTokenString = token.toUtf8().constData();
    const char *lToken = wTokenString.c_str();

    std::string wUnitString = unit.toUtf8().constData();
    const char *lUnitStr = wUnitString.c_str();

    std::string srvUidString = srv_uid.toUtf8().constData();
    const char *lSrvUidStr = srvUidString.c_str();

    uint256_t lValuePerUnitMax = {};

    uint256_t lValue = dap_chain_balance_scan(value.toUtf8().constData());
    if(IS_ZERO_256(lValue)) return getError(QString("Can't recognize value %1 as a number").arg(value));

    uint256_t lFee = dap_chain_balance_scan(fee.toUtf8().constData());
    if(IS_ZERO_256(lFee)) return getError(QString("Can't recognize value %1 as a number").arg(fee));

    dap_chain_net_srv_price_unit_uid_t lPriceUnit = { .enm = dap_chain_srv_str_to_unit_enum((char*)lUnitStr)};
    if(lPriceUnit.enm == SERV_UNIT_UNDEFINED) return getError(QString("Can't recognize unit %1. Unit must look like { B | SEC }").arg(unit));

    dap_chain_wallet_t *lWallet = dap_chain_wallet_open(lWalletName, lWalletPath, NULL);
    if(!lWallet) return getError(QString("Can't open wallet %1").arg(walletName));

    dap_chain_net_srv_uid_t lSrvUid = {};
    lSrvUid.uint64 = strtoll(lSrvUidStr, NULL, 10);
    if(!lSrvUid.uint64) return getError(QString("Can't find service UID %1").arg(srv_uid));

    dap_cert_t *lCertCond = dap_cert_find_by_name(lCert);
    if(!lCertCond)
    {
        dap_chain_wallet_close(lWallet);
        return getError(QString("Can't find cert %1").arg(cert));
    }

    dap_enc_key_t *lKeyFrom = dap_chain_wallet_get_key(lWallet, 0);
    dap_pkey_t *lKeyCond = dap_pkey_from_enc_key(lCertCond->enc_key);
    if(!lKeyCond)
    {
        dap_chain_wallet_close(lWallet);
        dap_enc_key_delete(lKeyFrom);
        return getError(QString("Cert %1 doesn't contain a valid public key").arg(cert));
    }

    dap_chain_datum_tx_t* l_tx = dap_chain_mempool_tx_create_cond_compose(lNetwork, lKeyFrom, lKeyCond, lToken, lValue, lValuePerUnitMax, lPriceUnit, lSrvUid, lFee, NULL, 0, lUrl, port);

    json_object * l_json_obj_ret = json_object_new_object();
    dap_chain_net_tx_to_json(l_tx, l_json_obj_ret);
    QByteArray result(json_object_to_json_string(l_json_obj_ret));
    dap_chain_datum_tx_delete(l_tx);
    dap_chain_wallet_close(lWallet);
    return result;
}
