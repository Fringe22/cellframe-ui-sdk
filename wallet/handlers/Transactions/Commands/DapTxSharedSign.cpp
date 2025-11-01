#include "DapTxSharedSign.h"
#include "../base/DapAbstractTransactionCommand.h"
#include "CommandKeys.h"

extern "C"
{
#include "dap_chain_tx_compose.h"
}

DapTxSharedSign::DapTxSharedSign(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSharedSign::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    const char *l_net_name = NULL;        //-net
    const char *l_url_str = NULL;         //-url
    const char *l_wallet_name_str = NULL; //-wallet
    const char *l_wallet_path_str = NULL; //-wallet_path
    const char *l_wallet_pass_str = NULL; //-wallet_pass
    const char *l_cert_name_str = NULL;   //-cert
    const char *l_tx_hash_str = NULL;     //-tx

    uint16_t l_port = 0;

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    // QString walletPath = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString walletPass = paramsMap.value(Dap::KeysParam::WALLET_PASSWORD).toString();
    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString txHash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxSharedSign requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxSharedSign requires parameter -network");
    if (walletName.isEmpty() && certName.isEmpty())
    //     return getError("DapTxSharedSign requires parameter -wallet or -cert");
    // if (walletPath.isEmpty())
        return getError("DapTxSharedSign requires parameter -wallet_path");
    if (txHash.isEmpty())
        return getError("DapTxSharedSign requires parameter -tx_in_hash");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string walletNameStd = walletName.toUtf8().constData();
    // std::string walletPathStd = walletPath.toUtf8().constData();
    std::string walletPassStd = walletPass.toUtf8().constData();
    std::string certNameStd = certName.toUtf8().constData();
    std::string txHashStd = txHash.toUtf8().constData();

    // Standard variable names
    l_net_name = networkStd.c_str();
    l_url_str = urlStd.c_str();
    l_wallet_name_str = walletNameStd.c_str();
    // l_wallet_path_str = walletPathStd.c_str();
    l_wallet_pass_str = walletPassStd.c_str();
    l_cert_name_str   = certNameStd == "" ? NULL : certNameStd.c_str();
    l_tx_hash_str = txHashStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    // Certificate path for encryption (NULL for unencrypted connection)
    const char *l_cert_path = NULL;

    // Call SDK compose function
    json_object *l_json_obj = dap_chain_tx_compose_wallet_shared_sign(l_net_id,
                                                                      l_net_name,
                                                                      l_native_ticker,
                                                                      l_url_str,
                                                                      l_port,
                                                                      l_cert_path,
                                                                      l_tx_hash_str,
                                                                      l_wallet_name_str,
                                                                      l_wallet_path_str,
                                                                      l_wallet_pass_str,
                                                                      l_cert_name_str);

    if (!l_json_obj)
    {
        return getError("Failed to create shared sign transaction");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));
    if (QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}
