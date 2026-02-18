#include "DapTxCondRefill.h"
#include "Factory/CommandRegistration.h"
#include "../base/DapAbstractTransactionCommand.h"
#include "CommandKeys.h"

extern "C"
{
#include "dap_chain_tx_compose.h"
}

#define DEBUG qDebug() << "[DapTxCondRefill] "
#define WARNING qWarning() << "[DapTxCondRefill] "

DapTxCondRefill::DapTxCondRefill(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxCondRefill::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    const char *l_net_name = NULL;        //-net
    const char *l_url_str = NULL;         //-url
    const char *l_wallet_addr_str = NULL; //-addr
    const char *l_value_str = NULL;       //-value
    const char *l_fee_str = NULL;         //-fee
    const char *l_tx_cond_hash_str = NULL; //-tx

    uint16_t l_port = 0;

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString txCondHash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString sourceUrl = QString::fromStdString(m_opContext.nodeUrl);

    if(sourceUrl.isEmpty())
        return getError("DapTxCondRefill requires parameter -sourceUrl");
    if(network.isEmpty())
        return getError("DapTxCondRefill requires parameter -network");
    if(walletAddr.isEmpty())
        return getError("DapTxCondRefill requires parameter -wallet address");
    if(value.isEmpty())
        return getError("DapTxCondRefill requires parameter -value");
    if(fee.isEmpty())
        return getError("DapTxCondRefill requires parameter -fee");
    if(txCondHash.isEmpty())
        return getError("DapTxCondRefill requires parameter -tx");

    QStringList urlList = getUrl(sourceUrl);
    if(urlList.size() == 1)
        return getError(urlList[0]);
    else if(urlList.isEmpty())
        return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string walletAddrStd = walletAddr.toUtf8().constData();
    std::string valueStd = value.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string txCondHashStd = txCondHash.toUtf8().constData();

    l_net_name = networkStd.c_str();
    l_url_str = urlStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_value_str = valueStd.c_str();
    l_fee_str = feeStd.c_str();
    l_tx_cond_hash_str = txCondHashStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    // Convert wallet address string to dap_chain_addr_t
    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    // Certificate path for encryption (NULL for unencrypted connection)
    const char *l_enc_cert_path = NULL;

    // Call SDK compose function
    // json_object *l_json_obj = dap_chain_tx_compose_tx_cond_refill(l_net_id,
    //                                                               l_net_name,
    //                                                               l_native_ticker,
    //                                                               l_url_str,
    //                                                               l_port,
    //                                                               l_enc_cert_path,
    //                                                               l_wallet_addr,
    //                                                               l_value_str,
    //                                                               l_fee_str,
    //                                                               l_tx_cond_hash_str);

    json_object *l_json_obj = NULL;
    if(!l_json_obj)
    {
        return getError("Failed to create conditional transaction refill");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));
    if(QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

REGISTER_COMMAND_WRITE(DapTxCondRefill, "transaction")
