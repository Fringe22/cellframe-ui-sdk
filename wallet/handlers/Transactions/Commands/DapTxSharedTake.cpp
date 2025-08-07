#include "DapTxSharedTake.h"
#include "../base/DapAbstractTransactionCommand.h"
#include "CommandKeys.h"
#include "DapCommonMethods.h"

extern "C"
{
#include "dap_chain_tx_compose.h"
}

DapTxSharedTake::DapTxSharedTake(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxSharedTake::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString txHash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString toAddr = paramsMap.value(Dap::KeysParam::ADDR_TO).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxSharedTake requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxSharedTake requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxSharedTake requires parameter -wallet address");
    if (txHash.isEmpty())
        return getError("DapTxSharedTake requires parameter -tx");
    if (toAddr.isEmpty())
        return getError("DapTxSharedTake requires parameter -to_addr");
    if (value.isEmpty())
        return getError("DapTxSharedTake requires parameter -value");
    if (fee.isEmpty())
        return getError("DapTxSharedTake requires parameter -fee");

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
    std::string txHashStd = txHash.toStdString();
    std::string valueStd = value.toStdString();
    std::string feeStd = fee.toStdString();
    std::string toAddrStd = toAddr.toStdString();
    std::string urlStd = url.toStdString();

    // Convert wallet address string to dap_chain_addr_t
    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(walletAddrStd.c_str());

    // Certificate path for encryption (NULL for unencrypted connection)
    const char *l_cert_path = NULL;

    // Call SDK compose function
    json_object *json_obj = dap_wallet_shared_funds_take_compose(
        networkStd.c_str(), l_wallet_addr,
        txHashStd.c_str(), valueStd.c_str(),
        feeStd.c_str(), toAddrStd.c_str(),
        urlStd.c_str(), port, l_cert_path);

    if (!json_obj)
    {
        return getError("Failed to create shared take transaction");
    }

    QByteArray result(json_object_to_json_string(json_obj));
    json_object_put(json_obj);
    return result;
}
