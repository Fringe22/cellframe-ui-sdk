#include "DapTxSharedHold.h"
#include "Factory/CommandRegistration.h"
#include "../base/DapAbstractTransactionCommand.h"
#include "CommandKeys.h"
#include "DapCommonMethods.h"

extern "C"
{
#include "dap_chain_tx_compose.h"
}

DapTxSharedHold::DapTxSharedHold(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSharedHold::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    const char *l_net_name = NULL;          //-net
    const char *l_url_str = NULL;           //-url
    const char *l_wallet_addr_str = NULL;   //-addr
    const char *l_ticker_str = NULL;        //-token
    const char *l_value_str = NULL;         //-value
    const char *l_fee_str = NULL;           //-fee
    const char *l_signs_minimum_str = NULL; //-signs_minimum
    const char *l_pkey_hashes_str = NULL;   //-pkey_hashes
    const char *l_tag_str = NULL;           //-tag

    uint16_t l_port = 0;

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString ticker = paramsMap.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString signsMinimum = paramsMap.value(Dap::KeysParam::SIGNS_MINIMUM).toString();
    QString pkeyHashes = paramsMap.value(Dap::KeysParam::PKEY_HASHES).toString();
    QString tag = paramsMap.value(Dap::KeysParam::TAG).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxSharedHold requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxSharedHold requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSharedHold requires parameter -wallet address");
    if (ticker.isEmpty())
        return getError("DapTxSharedHold requires parameter -token");
    if (value.isEmpty())
        return getError("DapTxSharedHold requires parameter -value");
    if (fee.isEmpty())
        return getError("DapTxSharedHold requires parameter -fee");
    if (signsMinimum.isEmpty())
        return getError("DapTxSharedHold requires parameter -signs_minimum");
    if (pkeyHashes.isEmpty())
        return getError("DapTxSharedHold requires parameter -pkey_hashes");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string walletAddrStd = walletAddr.toUtf8().constData();
    std::string tickerStd = ticker.toUtf8().constData();
    std::string valueStd = value.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string signsMinimumStd = signsMinimum.toUtf8().constData();
    std::string pkeyHashesStd = pkeyHashes.toUtf8().constData();
    std::string tagStd = tag.toUtf8().constData();

    l_net_name = networkStd.c_str();
    l_url_str = urlStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_ticker_str = tickerStd.c_str();
    l_value_str = valueStd.c_str();
    l_fee_str = feeStd.c_str();
    l_signs_minimum_str = signsMinimumStd.c_str();
    l_pkey_hashes_str = pkeyHashesStd.c_str();
    l_tag_str = tagStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    // Convert wallet address string to dap_chain_addr_t
    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    // Certificate path for encryption (NULL for unencrypted connection)
    const char *l_cert_path = NULL;

    // Call SDK compose function
    json_object *l_json_obj = dap_chain_tx_compose_wallet_shared_hold(l_net_id,
                                                                      l_net_name,
                                                                      l_native_ticker,
                                                                      l_url_str,
                                                                      l_port,
                                                                      l_cert_path,
                                                                      l_wallet_addr,
                                                                      l_ticker_str,
                                                                      l_value_str,
                                                                      l_fee_str,
                                                                      l_signs_minimum_str,
                                                                      l_pkey_hashes_str,
                                                                      l_tag_str);

    if (!l_json_obj)
    {
        return getError("Failed to create shared hold transaction");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));
    if (QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

REGISTER_COMMAND_WRITE(DapTxSharedHold, "transaction")
