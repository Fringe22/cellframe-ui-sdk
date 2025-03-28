#include "DapAbstractTransactionCommand.h"
#include "DapExpConvert.h"

DapAbstractTransactionCommand::DapAbstractTransactionCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCommand(asServiceName, parent)
{}

DapAbstractTransactionCommand::~DapAbstractTransactionCommand()
{}

QVariant DapAbstractTransactionCommand::respondToClient(const QVariant &args)
{
    QVariantMap paramsMap = args.toMap();
    QString message = checkParams(paramsMap);

    auto getErrorResult = [this, &args](const QString& errorMessage, const QJsonObject& result = QJsonObject()) -> QVariant
    {
        QJsonObject resultObject;
        addWeb3Result(resultObject, args);
        resultObject.insert(ERROR_KEY, {{"message", errorMessage}});
        qWarning() << "The transaction has not been sent!";
        qWarning() << "Params: " << args.toMap();
        if(!result.isEmpty())
        {
            qWarning() << "Result: " << result;
        }

        QJsonDocument resultDoc;
        resultDoc.setObject(resultObject);
        return resultDoc.toJson();
    };


    if(!message.isEmpty() && message != "OK")
    {
        return getErrorResult(message);
    }

    QJsonObject txObject = QJsonDocument::fromJson(createTx(paramsMap)).object();


    if(txObject.isEmpty())
    {
        return getErrorResult("No response has been received from the node", txObject);
    }
    if(!txObject.contains("result"))
    {
        return getErrorResult("There is no result block in the response.", txObject);
    }
    auto resultBlock = txObject.value("result");
    if(!resultBlock.isArray() || !resultBlock.toArray().first().isObject())
    {
        return getErrorResult("There have been changes in the output of the node.", txObject);
    }
    QJsonObject resultTxObject = resultBlock.toArray().first().toObject();

    QJsonObject infoObject;
    if(resultTxObject.contains("hash"))
    {
        infoObject.insert(Dap::JsonKeys::TX_HASH, resultTxObject.value("hash"));
        infoObject.insert(Dap::JsonKeys::SUCCESS, true);
    }
    else
    {
        infoObject.insert(Dap::JsonKeys::SUCCESS, false);
    }

    QJsonObject resultObject;
    addWeb3Result(resultObject, args);
    resultObject.insert(RESULT_KEY, infoObject);

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

QByteArray DapAbstractTransactionCommand::createTx(const QVariant &data)
{
    QVariantMap paramsMap = data.toMap();
    QString nodeMode = DapCommandList::getNodeMode(data);

    QString walletName     = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath     = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();

    QString networkName = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();

    // if(walletData.name.isEmpty() && nodeMode == Dap::NodeMode::LOCAL_MODE)
    // {
    //     qWarning()<<"Error create TX. Empty wallet name";
    //     return QByteArray();
    // }

    // if(walletData.path.isEmpty() && nodeMode == Dap::NodeMode::REMOTE_MODE)
    // {
    //     qWarning()<<"Error create TX. Empty wallet path";
    //     return QByteArray();
    // }

    // QByteArray changeArray = calculateChange(data, nodeMode);
    // if(changeArray.isEmpty())
    // {
    //     qWarning()<<"Error create TX. Empty change array";
    //     return QByteArray();
    // }

    QString errorMessage;
    QByteArray jsonTx = preparationJson(data, errorMessage);

    if(jsonTx.isEmpty())
    {
        QJsonObject txStruct;
        txStruct.insert(Dap::JsonKeys::ERROR_KEY, errorMessage);
        QJsonDocument doc(txStruct);
        return doc.toJson();
    }
    QByteArray signedJsonTx = signTx(jsonTx, walletName, walletPath);

    QJsonObject txStruct;
    txStruct.insert(Dap::KeysParam::CHAIN, "main");
    txStruct.insert(Dap::KeysParam::NET,    networkName);
    txStruct.insert("tx_obj", QJsonDocument::fromJson(signedJsonTx).object());

    QJsonDocument doc(txStruct);
    return sendTx(doc.toJson(), nodeMode);
}

int DapAbstractTransactionCommand::getTypeTx()
{
    return p_typeTx;
}

void DapAbstractTransactionCommand::setTypeTx(int type)
{
    p_typeTx = type;
}

QByteArray DapAbstractTransactionCommand::signTx(const QByteArray &txJson, const QString &walletName, const QString &walletPath)
{
    // if(nodeMode == Dap::NodeMode::LOCAL_MODE)
    // {
    //     QJsonObject txJsonObj = QJsonDocument::fromJson(txJson).object();
    //     QJsonArray itemsArr = txJsonObj["items"].toArray();

    //     QJsonObject signObj;
    //     signObj.insert(Dap::KeysParam::TYPE_TX,     "sign");
    //     signObj.insert(Dap::KeysParam::WALLET_NAME, walletData.name);

    //     itemsArr.append(signObj);

    //     txJsonObj.insert("items", itemsArr);
    //     QJsonDocument doc(txJsonObj);

    //     return doc.toJson();
    // }
    // else if(nodeMode == Dap::NodeMode::REMOTE_MODE)
    // {

    dap_chain_datum_tx_t *s_tx = NULL;
    dap_enc_key_t *s_key = NULL;

    s_key = DapWalletInterface::getWalletKey(walletName, walletPath);
    if(!s_key)
    {
        return QByteArray();
    }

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

    // }
    // else
    // {
    //     qWarning()<<"Error Sign TX. Unknown node mode: " << nodeMode;
    //     return QByteArray();
    // }
}

QByteArray DapAbstractTransactionCommand::calculateChange(const QVariant &data, const QString &nodeMode)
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

        changeTokenNative = walletOutputsProcessing(outputsReqeust(addr_from, net, tokenNative, sumTxOuts), sumTxOuts, tokenNative);

        return changeTokenNative;
    }
    else
    {
        Dap::Coin coin_sumFees("0.0");
        Dap::Coin coin_fee(fee.isEmpty() || fee == "0" ? "0.0" : fee);
        Dap::Coin coin_feeNet(feeNet.isEmpty() || feeNet == "0" ? "0.0" : feeNet);
        coin_sumFees = coin_fee + coin_feeNet;
        QString sumFees = coin_sumFees.toCoinsString();

        changeTokenNative = walletOutputsProcessing(outputsReqeust(addr_from, net, tokenNative, sumFees), sumFees, tokenNative, false);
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

bool DapAbstractTransactionCommand::checkStandartData(const QVariant &data)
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

QString DapAbstractTransactionCommand::checkParams(QVariantMap& data)
{
    if(!data.contains(Dap::KeysParam::NETWORK_NAME))
    {
        return "The network is not specified.";
    }
    QString network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString modeNode = DapCommandList::getNodeMode(data);
    if(!data.contains(Dap::KeysParam::FEE) || !data.contains(Dap::KeysParam::FEE_NET_ADDR))
    {
        auto fee = cmdList->getFee(network, modeNode);
        QString feeVal, feeDatoshi;
        if(!fee.validatorFeeList["median"].datoshi.isEmpty())
        {
            if(!data.contains(Dap::KeysParam::FEE))
            {
                feeDatoshi = fee.validatorFeeList["median"].datoshi;
                feeVal = fee.validatorFeeList["median"].coin;
            }
            else
            {
                QString fee = data.value(Dap::KeysParam::FEE).toString();
                if(DapExpConvert::isExp(fee))
                {
                    feeVal = DapExpConvert::expToFixed(fee);
                }
                else if(DapExpConvert::isDatoshi(fee))
                {
                    feeDatoshi = fee;
                    feeVal = DapExpConvert::datoshiToCoins(feeDatoshi);
                }
                else
                {
                    feeVal = fee;
                    feeDatoshi = DapExpConvert::coinsToDatoshi(fee);
                }
            }
            data.insert(Dap::KeysParam::FEE_DATOSHI,     feeDatoshi);
            data.insert(Dap::KeysParam::FEE,             feeVal);
            data.insert(Dap::KeysParam::FEE_NET,         fee.netCoins);
            data.insert(Dap::KeysParam::FEE_NET_DATOSHI, fee.netDatoshi);
            data.insert(Dap::KeysParam::FEE_NET_ADDR,    fee.netAddr);
            data.insert(Dap::KeysParam::TOKEN_NATIVE,    fee.netTicker);
        }
        else if(!data.contains(Dap::KeysParam::FEE))
        {
            return "There is no information about the validator's commission";
        }
    }

    QString address;
    if(data.contains(Dap::KeysParam::ADDR_FROM))
    {
        address = data.value(Dap::KeysParam::ADDR_FROM).toString();
    }
    else if(data.contains(Dap::KeysParam::WALLET_NAME))
    {
        QString walletName = data.value(Dap::KeysParam::WALLET_NAME).toString();
        if(data.contains(Dap::KeysParam::WALLET_PATH))
        {
            address = DapWalletInterface::getWalletAddress(walletName, data.value(Dap::KeysParam::WALLET_PATH).toString(), network);
        }
        else if(data.contains(Dap::KeysParam::PATH_LIST))
        {
            qInfo() << "The path to the wallet is not specified, we proceed to search through the project catalogs. The first wallet corresponding to the wallet name will be taken. If there are duplicates, they will be ignored.";
            auto walletArray = DapWalletInterface::getWalletList(data.value(Dap::KeysParam::PATH_LIST).toStringList());

            QString path;
            for(const auto& walletValue: walletArray)
            {
                QJsonObject wallet = walletValue.toObject();
                if(wallet.value(Dap::JsonKeys::NAME).toString() == walletName)
                {
                    path = wallet.value(Dap::JsonKeys::PATH).toString();
                    data.insert(Dap::KeysParam::WALLET_PATH, path);
                    qInfo() << QString("Wallet found in the %1 folder").arg(path);
                    break;
                }
            }
            if(path.isEmpty())
            {
                return "The path to the wallets was not found";
            }
            address = DapWalletInterface::getWalletAddress(walletName, path, network);
        }
        else
        {
            return "The path to the wallets was not found";
        }
    }
    if(address.isEmpty())
    {
        return "Couldn't find the wallet address.";
    }
    if(!data.contains(Dap::KeysParam::ADDR_FROM) || data.value(Dap::KeysParam::ADDR_FROM).toString().isEmpty())
    {
        data.insert(Dap::KeysParam::ADDR_FROM, address);
    }
    if(data.contains(Dap::KeysParam::TOKEN_NAME) && !data.contains(Dap::KeysParam::TOKEN_TICKER))
    {
        data.insert(Dap::KeysParam::TOKEN_TICKER, data.value(Dap::KeysParam::TOKEN_NAME).toString());
    }
    if(data.contains(Dap::KeysParam::ADDR))
    {
        data.insert(Dap::KeysParam::ADDR_TO, data.value(Dap::KeysParam::ADDR).toString());
    }
    return "OK";
}

QByteArray DapAbstractTransactionCommand::sendTx(const QByteArray &json, const QString &nodeMode)
{
    QVariantMap mapReq;
    mapReq.insert("method", "tx_create_json");
    mapReq.insert("arguments", json);

    auto result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeMode.toStdString())->nodeCommand_MAP(mapReq));
    return result.toUtf8();
}
