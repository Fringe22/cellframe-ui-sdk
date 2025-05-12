#include "DapTxStakeTake.h"
#include "dap_chain_tx_compose.h"
#include "handlers/Factory/DapWarkerFactory.h"

#define DEBUG qDebug() << "[DapTxStakeTake] "
#define WARNING qWarning() << "[DapTxStakeTake] "

DapTxStakeTake::DapTxStakeTake(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxStakeTake::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };
    const char *l_net_str = NULL;
    const char *l_wallet_str = NULL;
    const char *l_tx_str = NULL;
    const char *l_tx_burning_str = NULL;
    const char *l_chain_id_str = NULL;
    const char *l_value_fee_str = NULL;
    const char *l_url_str = NULL;
    const char *l_wallet_path = NULL;
    uint16_t   l_port = 0;

    QVariantMap paramsMap = data.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName      = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath      = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString hash            = paramsMap.value(Dap::KeysParam::TX_HASH).toString();
    QString fee             = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString sourceUrl       = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    QString chain           = paramsMap.value(Dap::KeysParam::CHAIN, "main").toString();

    if(sourceUrl.isEmpty()) return getError("DapTxStakeTake requires parameter -sourceUrl");
    if(network.isEmpty()) return getError("DapTxStakeTake requires parameter -network");
    if(walletName.isEmpty()) return getError("DapTxStakeTake requires parameter -walletName");
    if(walletPath.isEmpty()) return getError("DapTxStakeTake requires parameter -walletPath");
    if(hash.isEmpty()) return getError("DapTxStakeTake requires parameter -hash");
    if(fee.isEmpty()) return getError("DapTxStakeTake requires parameter -fee");

    QStringList urlList = getUrl(sourceUrl);
    if(urlList.size() == 1) return getError(urlList[0]);
    else if(urlList.isEmpty()) return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string hashStd = hash.toUtf8().constData();
    std::string walletNameStd = walletName.toUtf8().constData();
    std::string walletPathStd = walletPath.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string chainStd = chain.toUtf8().constData();

    l_net_str = networkStd.c_str();
    l_wallet_str = walletNameStd.c_str();
    l_tx_str = hashStd.c_str();
    l_chain_id_str = chainStd.c_str();
    l_value_fee_str = feeStd.c_str();
    l_url_str = urlStd.c_str();
    l_wallet_path = walletPathStd.c_str();

    json_object* l_json_obj = dap_cli_take_compose(l_net_str, l_chain_id_str, l_wallet_str, l_wallet_path, NULL, l_tx_str, /*l_tx_burning_str,*/ l_value_fee_str, l_url_str, l_port);
    QByteArray result(json_object_to_json_string(l_json_obj));
    if(QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

static DapWorkerAutoRegistrar<DapTxStakeTake> reg("DapTxStakeTake");
