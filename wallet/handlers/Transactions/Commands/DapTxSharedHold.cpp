#include "DapTxSharedHold.h"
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
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString tokenTicker = paramsMap.value(Dap::KeysParam::TOKEN_TICKER).toString();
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
    if (tokenTicker.isEmpty())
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

    uint16_t port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    // Convert QString to std::string for SDK
    std::string networkStd = network.toStdString();
    std::string walletAddrStd = walletAddr.toStdString();
    std::string tokenTickerStd = tokenTicker.toStdString();
    std::string valueStd = value.toStdString();
    std::string feeStd = fee.toStdString();
    std::string signsMinimumStd = signsMinimum.toStdString();
    std::string pkeyHashesStd = pkeyHashes.toStdString();
    std::string tagStd = tag.toStdString();
    std::string urlStd = url.toStdString();

    // Convert wallet address string to dap_chain_addr_t
    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(walletAddrStd.c_str());

    // Certificate path for encryption (NULL for unencrypted connection)
    const char *l_cert_path = NULL;

    // Call SDK compose function
    json_object *json_obj = dap_wallet_shared_funds_hold_compose(
        networkStd.c_str(), l_wallet_addr,
        tokenTickerStd.c_str(), valueStd.c_str(),
        feeStd.c_str(), signsMinimumStd.c_str(),
        pkeyHashesStd.c_str(), tagStd.c_str(),
        urlStd.c_str(), port, l_cert_path);

    if (!json_obj)
    {
        return getError("Failed to create shared hold transaction");
    }

    QByteArray result(json_object_to_json_string(json_obj));
    json_object_put(json_obj);
    return result;
}
