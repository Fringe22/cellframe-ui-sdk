#include "DapTxStakeLock.h"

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
    QJsonObject objTx = QJsonDocument::fromJson(data.toByteArray()).object();

    QString net             = objTx[Dap::KeysParam::NETWORK_NAME].toString();
    QString addr_from       = objTx[Dap::KeysParam::ADDR_FROM].toString();
    QString amount          = objTx[Dap::KeysParam::AMOUNT].toString();
    QString ticker          = objTx[Dap::KeysParam::TOKEN_TICKER].toString();
    QString nativeToken     = objTx[Dap::KeysParam::TOKEN_NATIVE].toString();
    QString fee             = objTx[Dap::KeysParam::FEE].toString();
    QString feeNet          = objTx[Dap::KeysParam::FEE_NET].toString();
    QString feeNetAddr      = objTx[Dap::KeysParam::FEE_NET_ADDR].toString();

//    QString timeStaking     = objTx[Dap::KeysParam::].toString();
//    QString reinvest        = objTx[Dap::KeysParam::].toString();
//    QString stakeNoBaseFlag = objTx[Dap::KeysParam::].toString();

    bool isNative = ticker == nativeToken;

    qInfo()<<"Stake lock data"
            << ". Addr from: " << addr_from
            << ". Amount: "    << amount
            << ". Token: "     << ticker
            << ". Type TX: "   << getTypeTx();

    //TODO: add IN_EMS and OUT_COND for DAP_CHAIN_TX_OUT_COND_SUBTYPE_SRV_STAKE_LOCK type

    //change
    // QJsonArray arrChange = QJsonDocument::fromJson(change.toByteArray()).array();

    QJsonObject txJson;

    QJsonArray itemsArray;

//    QJsonObject outItem;
//    outItem.insert(Dap::KeysParam::ADDR,          addr_to);
//    outItem.insert(Dap::KeysParam::TYPE_TX,       isNative ? "out" : "out_ext");
//    outItem.insert(Dap::KeysParam::VALUE,         amount);
//    outItem.insert(Dap::KeysParam::TOKEN_TICKER,  ticker);
//    itemsArray.append(outItem);

    QJsonObject feeItem;
    feeItem.insert(Dap::KeysParam::SUBTYPE,        "fee");
    feeItem.insert(Dap::KeysParam::TYPE_TX,        "out_cond");
    feeItem.insert(Dap::KeysParam::VALUE,          fee);
    feeItem.insert(Dap::KeysParam::TOKEN_TICKER,   nativeToken);
    itemsArray.append(feeItem);

    if(!feeNet.isEmpty() && feeNet != "0" && feeNet != "0.0")
    {
        QJsonObject feeNetItem;
        feeNetItem.insert(Dap::KeysParam::TYPE_TX,        isNative ? "out" : "out_ext");
        feeNetItem.insert(Dap::KeysParam::ADDR,           feeNetAddr);
        feeNetItem.insert(Dap::KeysParam::VALUE,          feeNet);
        feeNetItem.insert(Dap::KeysParam::TOKEN_TICKER,   nativeToken);
        itemsArray.append(feeNetItem);
    }

    // for(auto item: arrChange)
    // {
    //     itemsArray.append(item);
    // }

    txJson.insert("items",itemsArray);
    QJsonDocument doc(txJson);
    return doc.toJson();
}
