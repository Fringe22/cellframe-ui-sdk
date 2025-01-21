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

QByteArray DapAbstractTransactionCommand::signTx(QByteArray txJson, WalletData walletData, QString nodeMode)
{
    if(nodeMode == Dap::NodeMode::LOCAL_MODE)
    {
        QJsonObject txJsonObj = QJsonDocument::fromJson(txJson).object();
        QJsonArray itemsArr = txJsonObj["items"].toArray();

        QJsonObject signObj;
        signObj.insert(Dap::KeysParam::TYPE_TX,     "sign");
        signObj.insert(Dap::KeysParam::WALLET_NAME, walletData.name);

        itemsArr.append(signObj);

        txJsonObj.insert("items", itemsArr);
        QJsonDocument doc(txJsonObj);

        return doc.toJson();
    }
    else if(nodeMode == Dap::NodeMode::REMOTE_MODE)
    {
        dap_chain_datum_tx_t *s_tx = NULL;
        dap_enc_key_t *s_key = NULL;
        const char *s_wallet_path = walletData.path.toLocal8Bit().data();
        const char *s_wallet_pwd = walletData.password.toLocal8Bit().data();

        //Open wallet
        dap_chain_wallet_t *s_wallet = dap_chain_wallet_open_file(s_wallet_path, s_wallet_pwd, NULL);
        if(!s_wallet) {
            qWarning()<<"Can't open wallet " << s_wallet_path;
            return QByteArray();
        }
        //Get wallet key
        s_key = dap_chain_wallet_get_key(s_wallet, 0);
        dap_chain_wallet_close(s_wallet);

        //Datum ptocessing
        struct json_object *s_json = json_tokener_parse(txJson.data());
        if (dap_chain_net_tx_create_by_json(s_json, NULL, NULL, &s_tx, NULL, NULL) == 0){
            qInfo()<<"Successfully datum processing";
        } else {
            qWarning()<<"Can't create datum";
            return QByteArray();
        }

        //Sign datum
        dap_chain_datum_tx_add_sign_item(&s_tx, s_key);
        dap_enc_key_delete(s_key);

        //Convert signed datum to char
        json_object *s_out_json = json_object_new_object();
        char *s_out = NULL;
        if(!dap_chain_net_tx_to_json(s_tx, s_out_json))
        {
            const char *s_out_buf = json_object_to_json_string_ext(s_out_json, JSON_C_TO_STRING_PRETTY);
            s_out = dap_strdup(s_out_buf);
            json_object_put(s_out_json);
        }

        dap_chain_datum_tx_delete(s_tx);

        return s_out;
    }
    else
    {
        qWarning()<<"Error Sign TX. Unknown node mode: " << nodeMode;
        return QByteArray();
    }
}

QByteArray DapAbstractTransactionCommand::calculateChange(QVariant data, QString nodeMode)
{
    auto outputsReqeust = [nodeMode](QString addr, QString net, QString token, QString amount) -> QByteArray
    {
        //New Request
        QJsonObject args;
        args.insert(Dap::KeysParam::ADDR,         addr);
        args.insert(Dap::KeysParam::NET,          net);
        args.insert(Dap::KeysParam::TOKEN_TICKER, token);
        args.insert(Dap::KeysParam::VALUE,        amount);
        QJsonDocument doc(args);

        QVariantMap mapReq;
        mapReq.insert("method", "wallet");
        mapReq.insert("subcommand", "outputs");
        mapReq.insert("arguments", doc.toJson());

        auto result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeMode.toStdString())->nodeCommand_MAP(mapReq));

        //Old Request
//        auto requestChange = QString("wallet outputs -addr %1 -net %2 -token %3 -value %4")
//                                 .arg(addr)
//                                 .arg(net)
//                                 .arg(token)
//                                 .arg(amount);

//        auto result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeMode.toStdString())->nodeCommand(requestChange.toStdString()));

        return result.toUtf8();
    };


    QJsonObject objTx = QJsonDocument::fromJson(data.toByteArray()).object();

    QString addr_from    = objTx[Dap::KeysParam::ADDR_FROM].toString();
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
        Dap::Coin coin_fee(fee.isEmpty() || fee == "0" ? "0.0" : fee);
        Dap::Coin coin_feeNet(feeNet.isEmpty() || feeNet == "0" ? "0.0" : feeNet);
        coin_sumTxOuts += coin_fee + coin_feeNet;
        QString sumTxOuts = coin_sumTxOuts.toCoinsString();

        changeTokenNative = walletOutputsProcessing(outputsReqeust(addr_from, net, tokenNative, amount), sumTxOuts, tokenNative);

        return changeTokenNative;
    }
    else
    {
        Dap::Coin coin_sumFees("0.0");
        Dap::Coin coin_fee(fee.isEmpty() || fee == "0" ? "0.0" : fee);
        Dap::Coin coin_feeNet(feeNet.isEmpty() || feeNet == "0" ? "0.0" : feeNet);
        coin_sumFees = coin_fee + coin_feeNet;
        QString sumFees = coin_sumFees.toCoinsString();

        changeTokenNative = walletOutputsProcessing(outputsReqeust(addr_from, net, tokenNative, amount), sumFees, tokenNative);
        changeToken       = walletOutputsProcessing(outputsReqeust(addr_from, net, token, amount), amount, token, false);

        QJsonArray nativeTokenChangeArray = QJsonDocument::fromJson(changeTokenNative).array();
        QJsonArray tokenChangeArray = QJsonDocument::fromJson(changeToken).array();

        for(auto item: tokenChangeArray)
        {
            nativeTokenChangeArray.append(item);
        }

        QJsonDocument doc(nativeTokenChangeArray);

        return doc.toJson();
    }
}

QByteArray DapAbstractTransactionCommand::walletOutputsProcessing(QByteArray resultOutputs, QString amount , QString token, bool isNative)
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
        QJsonValue item = resultArr.first().toArray().first();
        resultObj = item.toObject();
    }
    else
    {
        qWarning()<<"Error. Don't parse wallet ouputs. RcvData: " << resultOutputs;
        return QByteArray();
    }

    if(!resultObj.contains("outs") || !resultObj["outs"].isArray())
    {
        qWarning()<<"Error. Empty outs. RcvData: " << resultOutputs;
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
        resultObj.insert(Dap::KeysParam::OUT_PREV_IDX, objOut[Dap::KeysParam::OUT_PREV_IDX].toInt());

        resultArray.append(resultObj);
    }

    if(!sumOuts.isEmpty() && sumOuts != "0.0")
    {
        Dap::Coin coin_sumTxOuts(amount);
        Dap::Coin coin_sumOuts(sumOuts);
        Dap::Coin coin_change("0.0");

        coin_change = coin_sumOuts - coin_sumTxOuts;

        QString valueChange = coin_change.toCoinsString();

        QJsonObject changeObject;
        changeObject.insert(Dap::KeysParam::TYPE_TX,         isNative ? "out" : "out_ext");
        changeObject.insert(Dap::KeysParam::VALUE,           valueChange);
        changeObject.insert(Dap::KeysParam::ADDR,            addr);
        changeObject.insert(Dap::KeysParam::TOKEN_TICKER,    token);

        resultArray.append(changeObject);
    }

    QJsonDocument docResult(resultArray);
    return docResult.toJson();
}

bool DapAbstractTransactionCommand::checkStandartData(QVariant data)
{
    QJsonObject objTx = QJsonDocument::fromJson(data.toByteArray()).object();

    QString addr_from    = objTx[Dap::KeysParam::ADDR_FROM].toString();
    QString net          = objTx[Dap::KeysParam::NETWORK_NAME].toString();
    QString token        = objTx[Dap::KeysParam::TOKEN_TICKER].toString();
    QString tokenNative  = objTx[Dap::KeysParam::TOKEN_NATIVE].toString();
    QString amount       = objTx[Dap::KeysParam::AMOUNT].toString();
    QString fee          = objTx[Dap::KeysParam::FEE].toString();

    if(   addr_from.isEmpty() || net.isEmpty()
       || token.isEmpty()     || tokenNative.isEmpty()
       || amount.isEmpty()    || amount == "0"
       || amount == "0.0"     || fee.isEmpty()
       || fee == "0")
    {
        return false;
    }

    return true;
}

QByteArray DapAbstractTransactionCommand::sendTx(QByteArray json, QString nodeMode)
{
    QVariantMap mapReq;
    mapReq.insert("method", "tx_create_json");
    mapReq.insert("arguments", json);

    auto result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeMode.toStdString())->nodeCommand_MAP(mapReq));
    return result.toUtf8();
}
