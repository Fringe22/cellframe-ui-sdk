#include "DapTxStakeLock.h"
#include "dap_chain_tx_compose.h"
#include "dap_chain_datum_tx.h"

#define DEBUG qDebug() << "[DapTxStakeLock] "
#define WARNING qWarning() << "[DapTxStakeLock] "

DapTxStakeLock::DapTxStakeLock(const QString &asServiceName, QObject *parent)
    : DapAbstractTransactionCommand(asServiceName, parent)
{

}

// QByteArray DapTxStakeLock::createTx(const QVariant &data, const QString &nodeMode)
// {
//     if(!checkStandartData(data))
//     {
//         qWarning()<<"Fail check data TX";
//         return QByteArray();
//     }

//     WalletData walletData;

//     walletData.name     = QJsonDocument::fromJson(data.toByteArray()).object()[Dap::KeysParam::WALLET_NAME].toString();
//     walletData.path     = QJsonDocument::fromJson(data.toByteArray()).object()[Dap::KeysParam::WALLET_PATH].toString();
//     walletData.password = QJsonDocument::fromJson(data.toByteArray()).object()[Dap::KeysParam::WALLET_PASSWORD].toString();
//     QString networkName = QJsonDocument::fromJson(data.toByteArray()).object()[Dap::KeysParam::NETWORK_NAME].toString();

//     if(walletData.name.isEmpty() && nodeMode == Dap::NodeMode::LOCAL_MODE)
//     {
//         qWarning()<<"Error create TX. Empty wallet name";
//         return QByteArray();
//     }

//     if(walletData.path.isEmpty() && nodeMode == Dap::NodeMode::REMOTE_MODE)
//     {
//         qWarning()<<"Error create TX. Empty wallet path";
//         return QByteArray();
//     }

//     QByteArray changeArray = calculateChange(data, nodeMode);
//     if(changeArray.isEmpty())
//     {
//         qWarning()<<"Error create TX. Empty change array";
//         return QByteArray();
//     }

//     QByteArray jsonTx = preparationJson(data, changeArray);

//     QByteArray signedJsonTx = signTx(jsonTx, walletData, nodeMode);
//     if(signedJsonTx.isEmpty())
//     {
//         qWarning()<<"Error create TX. Empty signed json";
//         return QByteArray();
//     }

//     QJsonObject txStruct;
//     txStruct.insert(Dap::KeysParam::CHAIN, "main");
//     txStruct.insert(Dap::KeysParam::NET,    networkName);
//     txStruct.insert("tx_obj", QJsonDocument::fromJson(signedJsonTx).object());

//     QJsonDocument doc(txStruct);
//     //    qDebug()<<doc.toJson();

//     QByteArray result = sendTx(doc.toJson(), nodeMode);

//     return result;
// }

QByteArray DapTxStakeLock::preparationJson(const QVariant& data,  QString& errorMessage)
{
    auto getError = [&errorMessage](const QString& message) -> QByteArray
    {
        errorMessage = message;
        WARNING << errorMessage;
        return QByteArray();
    };

    QVariantMap paramsMap = data.toMap();

    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString ticker          = paramsMap.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString value = paramsMap.value(Dap::KeysParam::AMOUNT).toString();

    QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath      = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString timeStaking = paramsMap.value(Dap::KeysParam::TIME_STAKING).toString();

    QString fee = paramsMap.value(Dap::KeysParam::FEE).toString();


    QString sourceUrl       = paramsMap.value(Dap::KeysParam::URL).toString();
    uint16_t port;
    QString url;

    QString errorUrl = parseUrl(sourceUrl, url, port);
    if(!errorUrl.isEmpty())
    {
        return getError("An unspecified url format");
    }
    std::string urlString = url.toUtf8().constData();
    const char* lUrl = urlString.c_str();

    if(network.isEmpty()) return getError("xchange_create requires parameter -network");
    if(walletName.isEmpty()) return getError("xchange_create requires parameter -walletName");
    if(walletPath.isEmpty()) return getError("xchange_create requires parameter -walletPath");
    if(ticker.isEmpty()) return getError("xchange_create requires parameter -ticker");
    if(value.isEmpty()) return getError("xchange_create requires parameter -value");
    if(fee.isEmpty()) return getError("xchange_create requires parameter -fee");
    if(timeStaking.isEmpty()) return getError("xchange_create requires parameter -timeStaking");

    std::string networkString = network.toUtf8().constData();
    const char *lNetwork = networkString.c_str();

    std::string wNameString = walletName.toUtf8().constData();
    const char *lWalletName = wNameString.c_str();

    std::string wPathString = walletPath.toUtf8().constData();
    const char *lWalletPath = wPathString.c_str();

    std::string tickerString = ticker.toUtf8().constData();
    const char *tickerChar = tickerString.c_str();
    {
        // Проверка токена ledger;list
    }

    std::string timeStakingString = timeStaking.toUtf8().constData();
    const char *timeStakingChar = timeStakingString.c_str();

    uint256_t lValue = dap_chain_balance_scan(value.toUtf8().constData());
    if(IS_ZERO_256(lValue)) return getError(QString("Can't recognize value %1 as a number").arg(value));

    uint256_t lFee = dap_chain_balance_scan(fee.toUtf8().constData());
    if(IS_ZERO_256(lFee)) return getError(QString("Can't recognize value %1 as a number").arg(fee));

    // dap_time_t lTimeStaking = dap_time_from_str_simplified(timeStakingChar);
    // if (0 == lTimeStaking) {
    //     return getError(QString("Error: Invalid time staking"));
    // }
    // dap_time_t lTimeNow = dap_time_now();
    // if (lTimeStaking < lTimeNow) {
    //     return getError(QString("Error: Time staking is in the past"));
    // }
    // lTimeStaking -= lTimeNow;


    dap_chain_wallet_t *lWallet = dap_chain_wallet_open(lWalletName, lWalletPath, NULL);
    if(!lWallet) return getError(QString("Can't open wallet %1").arg(walletName));



    dap_enc_key_t *lKeyFrom = dap_chain_wallet_get_key(lWallet, 0);

    dap_chain_datum_tx_t* l_tx; /*= dap_stake_lock_datum_create_compose(lNetwork, lKeyFrom,
                                                                     tickerChar, lValue, lFee,
                                                                     lTimeStaking, l_reinvest_percent,
                                                                     l_delegated_ticker_str, l_value_delegated, l_chain_id_str, lUrl, port);*/

    json_object * l_json_obj_ret = json_object_new_object();
    dap_chain_net_tx_to_json(l_tx, l_json_obj_ret);
    QByteArray result(json_object_to_json_string(l_json_obj_ret));

    dap_chain_datum_tx_delete(l_tx);
    dap_chain_wallet_close(lWallet);
    dap_enc_key_delete(lKeyFrom);

    return result;
//     QJsonObject objTx = QJsonDocument::fromJson(data.toByteArray()).object();

//     QString net             = objTx[Dap::KeysParam::NETWORK_NAME].toString();
//     QString addr_from       = objTx[Dap::KeysParam::ADDR_FROM].toString();
//     QString amount          = objTx[Dap::KeysParam::AMOUNT].toString();
//     QString ticker          = objTx[Dap::KeysParam::TOKEN_TICKER].toString();
//     QString nativeToken     = objTx[Dap::KeysParam::TOKEN_NATIVE].toString();
//     QString fee             = objTx[Dap::KeysParam::FEE].toString();
//     QString feeNet          = objTx[Dap::KeysParam::FEE_NET].toString();
//     QString feeNetAddr      = objTx[Dap::KeysParam::FEE_NET_ADDR].toString();

// //    QString timeStaking     = objTx[Dap::KeysParam::].toString();
// //    QString reinvest        = objTx[Dap::KeysParam::].toString();
// //    QString stakeNoBaseFlag = objTx[Dap::KeysParam::].toString();

//     bool isNative = ticker == nativeToken;

//     qInfo()<<"Stake lock data"
//             << ". Addr from: " << addr_from
//             << ". Amount: "    << amount
//             << ". Token: "     << ticker
//             << ". Type TX: "   << getTypeTx();

//     //TODO: add IN_EMS and OUT_COND for DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_STAKE_LOCK type

//     //change
//     // QJsonArray arrChange = QJsonDocument::fromJson(change.toByteArray()).array();

//     QJsonObject txJson;

//     QJsonArray itemsArray;

// //    QJsonObject outItem;
// //    outItem.insert(Dap::KeysParam::ADDR,          addr_to);
// //    outItem.insert(Dap::KeysParam::TYPE_TX,       isNative ? "out" : "out_ext");
// //    outItem.insert(Dap::KeysParam::VALUE,         amount);
// //    outItem.insert(Dap::KeysParam::TOKEN_TICKER,  ticker);
// //    itemsArray.append(outItem);

//     QJsonObject feeItem;
//     feeItem.insert(Dap::KeysParam::SUBTYPE,        "fee");
//     feeItem.insert(Dap::KeysParam::TYPE_TX,        "out_cond");
//     feeItem.insert(Dap::KeysParam::VALUE,          fee);
//     feeItem.insert(Dap::KeysParam::TOKEN_TICKER,   nativeToken);
//     itemsArray.append(feeItem);

//     if(!feeNet.isEmpty() && feeNet != "0" && feeNet != "0.0")
//     {
//         QJsonObject feeNetItem;
//         feeNetItem.insert(Dap::KeysParam::TYPE_TX,        isNative ? "out" : "out_ext");
//         feeNetItem.insert(Dap::KeysParam::ADDR,           feeNetAddr);
//         feeNetItem.insert(Dap::KeysParam::VALUE,          feeNet);
//         feeNetItem.insert(Dap::KeysParam::TOKEN_TICKER,   nativeToken);
//         itemsArray.append(feeNetItem);
//     }

//     // for(auto item: arrChange)
//     // {
//     //     itemsArray.append(item);
//     // }

//     txJson.insert("items",itemsArray);
//     QJsonDocument doc(txJson);
//     return doc.toJson();
}
