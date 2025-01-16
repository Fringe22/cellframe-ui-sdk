#include "DapAbstractTransactionCommand.h"

DapAbstractTransactionCommand::DapAbstractTransactionCommand(QObject *parent)
    : QObject{parent}
{
    p_cmdList = new DapCommandList();
}

DapAbstractTransactionCommand::~DapAbstractTransactionCommand()
{}

int DapAbstractTransactionCommand::getTypeTx()
{
    return p_typeTx;
}

void DapAbstractTransactionCommand::setTypeTx(int type)
{
    p_typeTx = type;
}

QByteArray DapAbstractTransactionCommand::createTx(QVariant data, QString nodeMode)
{}

QByteArray DapAbstractTransactionCommand::preparationJson(QVariant data, QVariant change)
{}

QByteArray DapAbstractTransactionCommand::signTx(QByteArray txJson)
{
    //TODO: need link dap_chain_net_tx
}

QByteArray DapAbstractTransactionCommand::calculateChange(QVariant data, QString nodeMode)
{
    auto outputsReqeust = [nodeMode](QString addr, QString net, QString token, QString amount) -> QByteArray
    {
        auto requestChange = QString("wallet outputs -addr %1 -net %2 -token %3 -value %4")
                                 .arg(addr)
                                 .arg(net)
                                 .arg(token)
                                 .arg(amount);

        auto result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeMode.toStdString())->nodeCommand(requestChange.toStdString()));

        qDebug()<< result.toUtf8();

        return result.toUtf8();
    };


    QJsonObject objTx = QJsonDocument::fromJson(data.toByteArray()).object();

    QString addr_from    = objTx[Dap::KeysParam::WALLET_ADDRESS].toString();
    QString net          = objTx[Dap::KeysParam::NETWORK_NAME].toString();
    QString token        = objTx[Dap::KeysParam::TOKEN_TICKER].toString();
    QString tokenNative  = objTx[Dap::KeysParam::TOKEN_NATIVE].toString();
    QString amount       = objTx[Dap::KeysParam::AMOUNT].toString();
    QString fee          = objTx[Dap::KeysParam::FEE].toString();
    QString feeNet       = objTx[Dap::KeysParam::FEE_NET].toString();

    QByteArray changeTokenNative;
    QByteArray changeToken;


    if(tokenNative == token)
    {
        Dap::Coin coin_sumTxOuts(amount);
        Dap::Coin coin_fee(fee.isEmpty() || fee == "0" || fee == "0.0"  ? "0.0" : fee);
        Dap::Coin coin_feeNet(feeNet.isEmpty() || feeNet == "0" || feeNet == "0.0" ? "0.0" : feeNet);
        coin_sumTxOuts += coin_fee + coin_feeNet;
        QString sumTxOuts = coin_sumTxOuts.toCoinsString();

        changeTokenNative = walletOutputsProcessing(outputsReqeust(addr_from, net, tokenNative, amount), sumTxOuts, tokenNative);

        return changeTokenNative;
    }
    else
    {
        Dap::Coin coin_sumFees("0.0");
        Dap::Coin coin_fee(fee.isEmpty() || fee == "0" || fee == "0.0"  ? "0.0" : fee);
        Dap::Coin coin_feeNet(feeNet.isEmpty() || feeNet == "0" || feeNet == "0.0" ? "0.0" : feeNet);
        coin_sumFees = coin_fee + coin_feeNet;
        QString sumFees = coin_sumFees.toCoinsString();

        changeTokenNative = walletOutputsProcessing(outputsReqeust(addr_from, net, tokenNative, amount), sumFees, tokenNative);

        changeToken = walletOutputsProcessing(outputsReqeust(addr_from, net, token, amount), amount, token);

        QJsonArray nativeTokenChangeArray = QJsonDocument::fromJson(changeTokenNative).array();
        QJsonArray tokenChangeArray = QJsonDocument::fromJson(changeTokenNative).array();

        for(auto item: tokenChangeArray)
        {
            nativeTokenChangeArray.append(item);
        }

        QJsonDocument doc(nativeTokenChangeArray);

        return doc.toJson();
    }
}

QByteArray DapAbstractTransactionCommand::walletOutputsProcessing(QByteArray resultOutputs, QString amount , QString token)
{
    QJsonDocument doc = QJsonDocument::fromJson(resultOutputs);
    QJsonObject obj = doc.object();
    QJsonObject resultObj;

    if(obj["result"].isObject())
    {
        QJsonObject resultObj = obj["result"].toObject();
        resultObj = resultObj["result"].toObject();
    }
    else if(obj["result"].isArray())
    {
        QJsonArray resultArr = obj["result"].toArray();
        resultObj = resultArr.first().toObject();
    }
    else
    {
        qWarning()<<"Error. Don't parese wallet ouputs. RcvData: " << resultOutputs;
        return QByteArray();
    }

    QJsonArray resultArray;
    QString sumOuts        = resultObj["total_value_coins"].toString();
    QString sumOutsDatoshi = resultObj["total_value_datoshi"].toString();
    QString addr           = resultObj["wallet_addr"].toString();

    for(auto item : resultObj["outs"].toArray())
    {
        QJsonObject objOut = item.toObject();
        QJsonObject resultObj;
        resultObj.insert(Dap::KeysParam::TYPE_TX,      "in");
        resultObj.insert(Dap::KeysParam::PREV_HASH,    objOut[Dap::KeysParam::PREV_HASH].toString());
        resultObj.insert(Dap::KeysParam::OUT_PREV_IDX, QString::number(objOut[Dap::KeysParam::OUT_PREV_IDX].toInt()));

        resultArray.append(resultObj);
    }

    Dap::Coin coin_sumTxOuts(amount);
    Dap::Coin coin_sumOuts(sumOuts);
    Dap::Coin coin_change("0.0");

    coin_change = coin_sumOuts - coin_sumTxOuts;

    QString valueChange = coin_change.toCoinsString();

    QJsonObject changeObject;
    changeObject.insert(Dap::KeysParam::TYPE_TX,         "out_ext");
    changeObject.insert(Dap::KeysParam::VALUE,           valueChange);
    changeObject.insert(Dap::KeysParam::ADDR,            addr);
    changeObject.insert(Dap::KeysParam::TOKEN_TICKER,    token);

    resultArray.append(changeObject);

    QJsonDocument docResult(resultArray);
    return docResult.toJson();
}

QByteArray DapAbstractTransactionCommand::sendTx(QByteArray json, QString nodeMode)
{
    QString jsonStr = QString::fromUtf8(json);

    auto sendTxCommand = QString("tx_create_json -json %1")
                                 .arg(jsonStr);

    auto result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeMode.toStdString())->nodeCommand(sendTxCommand.toStdString()));
    return result.toUtf8();
}

