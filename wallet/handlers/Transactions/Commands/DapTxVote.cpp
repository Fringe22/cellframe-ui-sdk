#include "DapTxVote.h"
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxVote] "
#define WARNING qWarning() << "[DapTxVote] "

DapTxVote::DapTxVote(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxVote::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    const char *l_cert_name = NULL;       //-cert
    const char *l_fee_str = NULL;         //-fee
    const char *l_wallet_addr_str = NULL; //-addr
    const char *l_hash_str = NULL;        //-hash
    const char *l_option_idx_str = NULL;  //-option_idx
    const char *l_net_str = NULL;         //-net
    const char *l_url_str = NULL;         //-url

    uint16_t l_port = 0;

    QVariantMap paramsMap = data.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString hash = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QString optionIndex = paramsMap.value(Dap::KeysParam::OPTION_IDX).toString();
    QString cert = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxVote requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxVote requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxVote requires parameter -wallet address");
    if (hash.isEmpty())
        return getError("DapTxVote requires parameter -hash");
    if (fee.isEmpty())
        return getError("DapTxVote requires parameter -fee");
    if (optionIndex.isEmpty())
        return getError("DapTxVote requires parameter -optionIndex");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string hashStd = hash.toUtf8().constData();
    std::string walletAddrStd = walletAddr.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string optionIndexStd = optionIndex.toUtf8().constData();
    std::string certStd = cert.toUtf8().constData();
    if (!certStd.empty())
    {
        l_cert_name = certStd.c_str();
    }

    l_net_str = networkStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_hash_str = hashStd.c_str();
    l_option_idx_str = optionIndexStd.c_str();
    l_fee_str = feeStd.c_str();
    l_url_str = urlStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object *l_json_obj = dap_chain_tx_compose_poll_vote(l_net_id,
                                                             l_net_str,
                                                             l_native_ticker,
                                                             l_url_str,
                                                             l_port,
                                                             NULL,
                                                             l_hash_str,
                                                             l_cert_name,
                                                             l_fee_str,
                                                             l_wallet_addr,
                                                             l_option_idx_str);

    if (!l_json_obj)
    {
        return getError("Failed to create vote transaction");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));
    if (QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

REGISTER_COMMAND_WRITE(DapTxVote, "transaction")
