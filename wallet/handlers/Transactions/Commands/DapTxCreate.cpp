#include "DapTxCreate.h"
#include "dap_common.h"
#include <string>
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"

#define DEBUG qDebug() << "[DapTxCreate] "
#define WARNING qWarning() << "[DapTxCreate] "

DapTxCreate::DapTxCreate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{
}

QByteArray DapTxCreate::preparationJson(const QVariant &data, QString &errorMessage)
{
    auto getError = [&errorMessage](const QString &message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    const char *addr_base58_to = NULL;
    const char *l_val = NULL;             //-value
    const char *l_wallet_addr_str = NULL; //-addr
    const char *l_token_ticker = NULL;    //-token
    const char *l_net_name = NULL;        //-net
    const char *l_chain_name = NULL;      //-chain
    const char *l_url_str = NULL;         //-url
    const char *l_fee_str = NULL;         //-fee
    uint16_t l_port = 0;

    QVariantMap paramsMap = data.toMap();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();

    QString addrTo = paramsMap.value(Dap::KeysParam::ADDR_TO).toString();

    auto variantToStringList = [](const QVariant &variant) -> QStringList
    {
        QStringList result;
        if (variant.canConvert<QStringList>())
        {
            result = variant.toStringList();
        }
        else if (variant.canConvert<QJsonArray>())
        {
            QJsonArray jsonArray = variant.toJsonArray();
            for (const QJsonValue &value : jsonArray)
            {
                result.append(value.toString());
            }
        }
        return result;
    };

    QStringList addressesTo = variantToStringList(paramsMap.value(Dap::KeysParam::ADDRESSES_TO));

    QString amount = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QStringList amountList = variantToStringList(paramsMap.value(Dap::KeysParam::AMOUNT_LIST));

    QString ticker = paramsMap.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();

    QString sourceUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if (sourceUrl.isEmpty())
        return getError("DapTxCreate requires parameter -sourceUrl");
    if (network.isEmpty())
        return getError("DapTxCreate requires parameter -network");
    if (walletAddr.isEmpty())
        return getError("DapTxCreate requires parameter -wallet address");
    if (ticker.isEmpty())
        return getError("DapTxCreate requires parameter -ticker");
    if (fee.isEmpty())
        return getError("DapTxCreate requires parameter -fee");

    QStringList urlList = getUrl(sourceUrl);
    if (urlList.size() == 1)
        return getError(urlList[0]);
    else if (urlList.isEmpty())
        return getError("The node url is not specified.");

    l_port = urlList[1].toInt();
    QString url = resolveIpFromName(urlList[0]);

    auto getStringTo = [](const QString &str, const QStringList &list) -> QString
    {
        QString result;
        if (!str.isEmpty())
        {
            result = str;
        }
        else if (!list.isEmpty())
        {
            int count = 0;
            for (const auto &item : list)
            {
                if (!item.isEmpty())
                {
                    if (count != 0)
                    {
                        result.append(',');
                    }
                    result.append(item);
                }
            }
        }
        return result;
    };
    QString addrListTo = getStringTo(addrTo, addressesTo);
    QString valTo = getStringTo(amount, amountList);

    std::string urlStd = url.toUtf8().constData();
    std::string networkStd = network.toUtf8().constData();
    std::string walletAddrStd = walletAddr.toUtf8().constData();
    std::string feeStd = fee.toUtf8().constData();
    std::string tickerStd = ticker.toUtf8().constData();
    std::string addrListToStd = addrListTo.toUtf8().constData();
    std::string valToStd = valTo.toUtf8().constData();

    addr_base58_to = addrListToStd.c_str();
    l_val = valToStd.c_str();
    l_wallet_addr_str = walletAddrStd.c_str();
    l_token_ticker = tickerStd.c_str();
    l_net_name = networkStd.c_str();
    l_url_str = urlStd.c_str();
    l_fee_str = feeStd.c_str();

    dap_chain_net_id_t l_net_id = {.uint64 = m_netMap.value(network).first};
    const char *l_native_ticker = m_netMap.value(network).second;

    dap_chain_addr_t *l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object *l_json_obj = dap_chain_tx_compose_tx_create(l_net_id,
                                                             l_net_name,
                                                             l_native_ticker,
                                                             l_url_str,
                                                             l_port,
                                                             NULL,//cert encrypt
                                                             l_token_ticker,
                                                             l_val,
                                                             NULL,//time unlock
                                                             l_fee_str,
                                                             addr_base58_to,
                                                             l_wallet_addr);
    if (!l_json_obj)
    {
        return getError("Failed to create transaction");
    }

    QByteArray result(json_object_to_json_string(l_json_obj));
    if (QString error = getJsonErrors(result); !error.isEmpty())
    {
        return getError(error);
    }

    return result;
}

REGISTER_COMMAND_WRITE(DapTxCreate, "transaction")
