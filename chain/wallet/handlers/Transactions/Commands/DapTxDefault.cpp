#include "DapTxDefault.h"

DapTxDefault::DapTxDefault(DapAbstractTransactionCommand *parent)
    : DapAbstractTransactionCommand{parent}
{

}

QByteArray DapTxDefault::createTx(QVariant data, QString nodeMode)
{
    bool ok = checkStandartData(data);
    if(!ok)
    {
        qWarning()<<"Fail check data TX";
        return QByteArray();
    }

    QString walletName = QJsonDocument::fromJson(data.toByteArray()).object()[Dap::KeysParam::WALLET_NAME].toString();

    QByteArray changeArray = calculateChange(data, nodeMode);
    QByteArray jsonTx = preparationJson(data, changeArray);
    QByteArray signedJsonTx = signTx(jsonTx, walletName, nodeMode);

    QByteArray result = sendTx(signedJsonTx, nodeMode);

    return result;
}

QByteArray DapTxDefault::preparationJson(QVariant data, QVariant change)
{
    QJsonObject objTx = QJsonDocument::fromJson(data.toByteArray()).object();

    QString net         = objTx[Dap::KeysParam::NETWORK_NAME].toString();
    QString addr_from   = objTx[Dap::KeysParam::ADDR_FROM].toString();
    QString addr_to     = objTx[Dap::KeysParam::ADDR_TO].toString();
    QString amount      = objTx[Dap::KeysParam::AMOUNT].toString();
    QString ticker      = objTx[Dap::KeysParam::TOKEN_TICKER].toString();
    QString nativeToken = objTx[Dap::KeysParam::TOKEN_NATIVE].toString();
    QString fee         = objTx[Dap::KeysParam::FEE].toString();
    QString feeNet      = objTx[Dap::KeysParam::FEE_NET].toString();
    QString feeNetAddr  = objTx[Dap::KeysParam::FEE_NET_ADDR].toString();

    //change
    QJsonArray arrChange = QJsonDocument::fromJson(change.toByteArray()).array();

    QJsonObject txJson;
    txJson.insert(Dap::KeysParam::CHAIN,        "main");
    txJson.insert(Dap::KeysParam::NETWORK_NAME, net);

    QJsonArray itemsArray;

    QJsonObject outItem;
    outItem.insert(Dap::KeysParam::ADDR,          addr_to);
    outItem.insert(Dap::KeysParam::TYPE_TX,       "out_ext");
    outItem.insert(Dap::KeysParam::VALUE,         amount);
    outItem.insert(Dap::KeysParam::TOKEN_TICKER,  ticker);
    itemsArray.append(outItem);

    QJsonObject feeItem;
    feeItem.insert(Dap::KeysParam::SUBTYPE,        "fee");
    feeItem.insert(Dap::KeysParam::TYPE_TX,        "out_cond");
    feeItem.insert(Dap::KeysParam::VALUE,          fee);
    feeItem.insert(Dap::KeysParam::TOKEN_TICKER,   nativeToken);
    itemsArray.append(feeItem);

    if(!feeNet.isEmpty() && feeNet != "0" && feeNet != "0.0")
    {
        QJsonObject feeNetItem;
        feeNetItem.insert(Dap::KeysParam::TYPE_TX,        "out_ext");
        feeNetItem.insert(Dap::KeysParam::ADDR,           feeNetAddr);
        feeNetItem.insert(Dap::KeysParam::VALUE,          feeNet);
        feeNetItem.insert(Dap::KeysParam::TOKEN_TICKER,   nativeToken);
        itemsArray.append(feeNetItem);
    }

    for(auto item: arrChange)
    {
        itemsArray.append(item);
    }

    txJson.insert("items",itemsArray);
    QJsonDocument doc(txJson);
    return doc.toJson();
}
