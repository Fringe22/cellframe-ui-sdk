#include "DapTxCreate.h"
#include "dap_common.h"
#include <string>
#include "dap_chain_tx_compose.h"

#define DEBUG qDebug() << "[DapTxCreate] "
#define WARNING qWarning() << "[DapTxCreate] "

DapTxCreate::DapTxCreate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{}

QByteArray DapTxCreate::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();
    QString network         = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName      = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath      = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();

    QString addrTo          = paramsMap.value(Dap::KeysParam::ADDR_TO).toString();
    QStringList addressesTo = paramsMap.value(Dap::KeysParam::ADDRESSES_TO).toStringList();

    QString amount          = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QStringList amountList  = paramsMap.value(Dap::KeysParam::AMOUNT_LIST).toStringList();

    QString ticker          = paramsMap.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString fee             = paramsMap.value(Dap::KeysParam::FEE).toString();

    QString sourceUrl             = paramsMap.value(Dap::KeysParam::NODE_URL).toString();

    if(sourceUrl.isEmpty()) return getError("xchange_create requires parameter -sourceUrl");
    if(network.isEmpty()) return getError("xchange_create requires parameter -network");
    if(walletName.isEmpty()) return getError("xchange_create requires parameter -walletName");
    if(walletPath.isEmpty()) return getError("xchange_create requires parameter -walletPath");
    if(ticker.isEmpty()) return getError("xchange_create requires parameter -ticker");
    if(sourceUrl.isEmpty()) return getError("xchange_create requires parameter -sourceUrl");
    if(fee.isEmpty()) return getError("xchange_create requires parameter -fee");

    QStringList urlList = getUrl(sourceUrl);
    if(urlList.size() == 1) return getError(urlList[0]);
    else if(urlList.isEmpty()) return getError("The node url is not specified.");

    int port = urlList[1].toInt();
    QString url = urlList[0];

    std::string urlString = url.toUtf8().constData();
    const char* urlChar = urlString.c_str();

    std::string networkString = network.toUtf8().constData();
    const char *networkChar = networkString.c_str();

    std::string wNameString = walletName.toUtf8().constData();
    const char *wNameChar = wNameString.c_str();

    std::string wPathString = walletPath.toUtf8().constData();
    const char *wPathChar = wPathString.c_str();

    std::string tickerString = ticker.toUtf8().constData();
    const char *tickerChar = tickerString.c_str();

    auto getStringList = [](QStringList& list, const QString& str)
    {
        if(list.isEmpty() && !str.isEmpty())
        {
            list.append(str);
        }
    };
    getStringList(addressesTo, addrTo);
    getStringList(amountList, amount);
    if(addressesTo.size() != amountList.size())
    {
        return getError("Discrepancy between the number of addresses and the amounts to be sent.");
    }

    if(addressesTo.isEmpty()) return getError("xchange_create requires parameter -addrTo");

    size_t addrCount = addressesTo.size();
    dap_chain_addr_t **addrList = NULL;
    uint256_t *valueList = NULL;
    uint256_t lFee = dap_chain_balance_scan(fee.toUtf8().constData());
    if(IS_ZERO_256(lFee)) return getError(QString("Can't recognize value %1 as a number").arg(fee));

    addrList = DAP_NEW_Z_COUNT(dap_chain_addr_t *, addrCount);
    valueList = DAP_NEW_Z_COUNT(uint256_t, addrCount);
    for(size_t i = 0; i < addrCount; i++ )
    {
        addrList[i] = dap_chain_addr_from_str(addressesTo[i].toUtf8().constData());
        if(!addrList[i])
        {
            for (size_t j = 0; j < i; ++j)
            {
                DAP_DELETE(addrList[j]);
            }
            DAP_DELETE(addrList);
            DAP_DELETE(valueList);
            return getError("destination address is invalid.");
        }
        valueList[i] = dap_chain_balance_scan(amountList[i].toUtf8().constData());
        if(IS_ZERO_256(valueList[i]))
        {
            for (size_t j = 0; j < i; ++j)
            {
                DAP_DELETE(addrList[j]);
            }
            DAP_DELETE(addrList);
            DAP_DELETE(valueList);
            return getError("tx_create requires parameter '-value' to be valid uint256 value.");
        }
    }

    dap_chain_wallet_t * lWallet = dap_chain_wallet_open(wNameChar, wPathChar, NULL);
    if(!lWallet)
    {
        return getError(QString("Can't open wallet %1").arg(walletName));
    }

    dap_chain_addr_t *addrFrom = dap_chain_wallet_get_addr(lWallet, NET_LIST.value(network));
    for (size_t i = 0; i < addrCount; ++i)
    {
        if (dap_chain_addr_compare(addrList[i], addrFrom))
        {
            for (size_t j = 0; j < addrCount; ++j)
            {
                DAP_DELETE(addrList[j]);
            }
            DAP_DELETE(addrList);
            DAP_DELETE(valueList);
            return getError("The transaction cannot be directed to the same address as the source.");
        }
    }

    dap_chain_datum_tx_t* l_tx = dap_chain_datum_tx_create_compose(networkChar, addrFrom, addrList, tickerChar, valueList, lFee, addrCount, urlChar, port);

    json_object * l_json_obj_ret = json_object_new_object();
    dap_chain_net_tx_to_json(l_tx, l_json_obj_ret);
    QByteArray result(json_object_to_json_string(l_json_obj_ret));
    dap_chain_wallet_close(lWallet);
    return result;
}
