#include "DapTxCreate.h"
#include "dap_common.h"
#include <string>
#include "dap_chain_tx_compose.h"
#include "DapCoin.h"

#define DEBUG qDebug() << "[DapTxCreate] "
#define WARNING qWarning() << "[DapTxCreate] "

DapTxCreate::DapTxCreate(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{}

QByteArray DapTxCreate::preparationJson(const QVariant& data,  QString& errorMessage)
{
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

    QString url             = paramsMap.value(Dap::KeysParam::URL).toString();

    std::string networkString = network.toUtf8().constData();
    const char *networkChar = networkString.c_str();

    std::string wNameString = walletName.toUtf8().constData();
    const char *wNameChar = wNameString.c_str();

    std::string wPathString = walletPath.toUtf8().constData();
    const char *wPathChar = wPathString.c_str();

    std::string tickerString = ticker.toUtf8().constData();
    const char *tickerChar = tickerString.c_str();

    QStringList urlList = url.split(':');

    int size = urlList.size();

    std::string urlString = (size == 1 || size == 2) ? urlList.first().toUtf8().constData() : "";
    const char* urlChar = (size == 1 || size == 2) ? urlString.c_str() : NULL;

    uint16_t port = 8081;
    if(size == 2)
    {
        port = urlList[1].toInt();
    }
    else if(size < 1 || size > 2)
    {
        errorMessage = "An unspecified url format";
        WARNING << errorMessage;
        return QByteArray();
    }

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
        errorMessage = "Discrepancy between the number of addresses and the amounts to be sent.";
        WARNING << errorMessage;
        return QByteArray();
    }

    size_t addrCount = addressesTo.size();
    dap_chain_addr_t **addrList = NULL;
    uint256_t *valueList = NULL;
    uint256_t valueFee = dap_chain_balance_scan(fee.toUtf8().constData());

    if (IS_ZERO_256(valueFee))
    {
        errorMessage = "tx_create requires parameter '-fee' to be valid uint256";
        WARNING << errorMessage;
        return QByteArray();
    }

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
            errorMessage = "destination address is invalid.";
            WARNING << errorMessage;
            return QByteArray();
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
            errorMessage = "tx_create requires parameter '-value' to be valid uint256 value.";
            WARNING << errorMessage;
            return QByteArray();
        }
    }

    dap_chain_wallet_t * l_wallet = dap_chain_wallet_open(wNameChar, wPathChar, NULL);
    if(!l_wallet)
    {
        errorMessage = QString("Can't open wallet %1").arg(walletName);
        WARNING << errorMessage;
        return QByteArray();
    }

    dap_chain_addr_t *addrFrom = dap_chain_wallet_get_addr(l_wallet, NET_LIST.value(network));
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
            errorMessage = "The transaction cannot be directed to the same address as the source.";
            DEBUG << errorMessage;
            return QByteArray();
        }
    }

    dap_chain_datum_tx_t* l_tx = dap_chain_datum_tx_create_compose(networkChar, addrFrom, addrList, tickerChar, valueList, valueFee, addrCount, urlChar, port);

    json_object * l_json_obj_ret = json_object_new_object();
    dap_chain_net_tx_to_json(l_tx, l_json_obj_ret);
    QByteArray result(json_object_to_json_string(l_json_obj_ret));

    // auto str = QString::fromUtf8(json_object_to_json_string(l_json_obj_ret)) ;
    // qDebug() << str;

    return result;

}
