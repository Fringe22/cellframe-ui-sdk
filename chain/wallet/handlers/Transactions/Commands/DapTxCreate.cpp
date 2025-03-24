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

QByteArray DapTxCreate::preparationJson(const QVariant& data, const QVariant& change)
{
    QVariantMap paramsMap = data.toMap();
    QString network         = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName      = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath      = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    // QString addrFrom        = paramsMap.value(Dap::KeysParam::ADDR_FROM).toString();

    QString addrTo          = paramsMap.value(Dap::KeysParam::ADDR_TO).toString();
    QStringList addressesTo = paramsMap.value(Dap::KeysParam::ADDRESSES_TO).toStringList();

    QString amount          = paramsMap.value(Dap::KeysParam::AMOUNT).toString();
    QStringList amountList  = paramsMap.value(Dap::KeysParam::AMOUNT_LIST).toStringList();

    QString ticker          = paramsMap.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString nativeToken     = paramsMap.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    QString fee             = paramsMap.value(Dap::KeysParam::FEE).toString();
    QString feeNet          = paramsMap.value(Dap::KeysParam::FEE_NET).toString();
    QString feeNetAddr      = paramsMap.value(Dap::KeysParam::FEE_NET_ADDR).toString();

    const char *networkChar = network.toUtf8().constData();
    const char *walletNameChar = walletName.toUtf8().constData();
    const char *walletPathChar = walletPath.toUtf8().constData();
    const char *tickerChar = ticker.toUtf8().constData();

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
        WARNING << "Discrepancy between the number of addresses and the amounts to be sent.";
        return QByteArray();
    }

    size_t addrCount = addressesTo.size();
    dap_chain_addr_t **addrList = NULL;
    uint256_t *valueList = NULL;
    uint256_t valueFee = dap_chain_balance_scan(fee.toUtf8().constData());

    if (IS_ZERO_256(valueFee))
    {
        WARNING << "tx_create requires parameter '-fee' to be valid uint256";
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
            WARNING << "destination address is invalid.";
            return QByteArray();
        }
        valueList[i] = dap_chain_balance_scan(amountList[i].toUtf8().constData());//dap_chain_balance_scan(l_value_array[i]);
        if(IS_ZERO_256(valueList[i]))
        {
            for (size_t j = 0; j < i; ++j)
            {
                DAP_DELETE(addrList[j]);
            }
            DAP_DELETE(addrList);
            DAP_DELETE(valueList);
            WARNING << "tx_create requires parameter '-value' to be valid uint256 value.";
            return QByteArray();
        }
    }

    dap_chain_wallet_t * l_wallet = dap_chain_wallet_open(walletNameChar, walletPathChar, NULL);
    if(!l_wallet)
    {
        WARNING << QString("Can't open wallet %1").arg(walletName);
        return QByteArray();
    }
    // const char *addrFromChar = addrFrom.toUtf8().constData();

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
            DEBUG << "The transaction cannot be directed to the same address as the source.";
            return QByteArray();
        }
    }

    dap_chain_datum_tx_t* l_tx = dap_chain_datum_tx_create_compose(networkChar, addrFrom, addrList, tickerChar, valueList, valueFee, addrCount);

    json_object * l_json_obj_ret = json_object_new_object();
    dap_chain_net_tx_to_json(l_tx, l_json_obj_ret);

    // auto getCharArray = [](const QStringList& list) -> char**
    // {
    //     int size = list.size();

    //     char** charArray = new char*[size + 1];

    //     for (int i = 0; i < size; ++i) {
    //         QByteArray byteArray = list[i].toUtf8();
    //         charArray[i] = new char[byteArray.size() + 1];
    //         std::strcpy(charArray[i], byteArray.constData());
    //     }

    //     charArray[size] = nullptr;

    //     return charArray;
    // };

    // QJsonObject objTx = QJsonDocument::fromJson(data.toByteArray()).object();



    // bool isNative = ticker == nativeToken;

    // qInfo()<<"TX create data"
    //         << ". Addr from: " << addr_from
    //         << ". Addr to: "   << addr_to
    //         << ". Amount: "    << amount
    //         << ". Token: "     << ticker
    //         << ". Type TX: "   << getTypeTx();

    //change
    // QJsonArray arrChange = QJsonDocument::fromJson(change.toByteArray()).array();

    QJsonObject txJson;

    QJsonArray itemsArray;

    // QJsonObject outItem;
    // outItem.insert(Dap::KeysParam::ADDR,          addr_to);
    // outItem.insert(Dap::KeysParam::TYPE_TX,       isNative ? "out" : "out_ext");
    // outItem.insert(Dap::KeysParam::VALUE,         amount);
    // outItem.insert(Dap::KeysParam::TOKEN_TICKER,  ticker);
    // itemsArray.append(outItem);

    // QJsonObject feeItem;
    // feeItem.insert(Dap::KeysParam::SUBTYPE,        "fee");
    // feeItem.insert(Dap::KeysParam::TYPE_TX,        "out_cond");
    // feeItem.insert(Dap::KeysParam::VALUE,          fee);
    // feeItem.insert(Dap::KeysParam::TOKEN_TICKER,   nativeToken);
    // itemsArray.append(feeItem);

    // if(!feeNet.isEmpty() && feeNet != "0" && feeNet != "0.0")
    // {
    //     QJsonObject feeNetItem;
    //     feeNetItem.insert(Dap::KeysParam::TYPE_TX,        isNative ? "out" : "out_ext");
    //     feeNetItem.insert(Dap::KeysParam::ADDR,           feeNetAddr);
    //     feeNetItem.insert(Dap::KeysParam::VALUE,          feeNet);
    //     feeNetItem.insert(Dap::KeysParam::TOKEN_TICKER,   nativeToken);
    //     itemsArray.append(feeNetItem);
    // }

    // for(auto item: arrChange)
    // {
    //     itemsArray.append(item);
    // }

    txJson.insert("items",itemsArray);
    QJsonDocument doc(txJson);
    return doc.toJson();
}
