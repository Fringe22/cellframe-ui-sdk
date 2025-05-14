#include "DapGetWalletOutputsCommand.h"
#include "CellframeNode.h"
#include "DapCoin.h"
#include "SDKInterface/DapWalletInterface.h"
#include "handlers/Factory/DapWarkerFactory.h"

#define DEBUG qDebug() << "[DapGetWalletOutputsCommand] "
#define WARNING qWarning() << "[DapGetWalletOutputsCommand] "

DapGetWalletOutputsCommand::DapGetWalletOutputsCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetWalletOutputsCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    QJsonObject resultObject;
    auto getErrorResult = [this, &args](const QString& errorMessage) -> QVariant
    {
        QJsonObject resultObject;
        addWeb3Result(resultObject, args);
        WARNING << "Error: " << errorMessage;

        resultObject.insert(ERROR_KEY, QJsonObject{{"message", errorMessage}});
        WARNING << "Params: " << args.toMap();

        QJsonDocument resultDoc;
        resultDoc.setObject(resultObject);
        return resultDoc.toJson();
    };

    QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    if(walletName.isEmpty()) return getErrorResult("The wallet name is specified");
    if(walletPath.isEmpty()) return getErrorResult(QString("The %1 wallet is not supported.").arg(walletName));
    if(network.isEmpty()) return getErrorResult("The network is specified");
    if(nodeUrl.isEmpty()) return getErrorResult("The nodeUrl is specified");

    if(QString address = DapWalletInterface::getWalletAddress(walletName, walletPath, network); !address.isEmpty())
    {
        paramsMap.insert(Dap::KeysParam::WALLET_ADDRESS, address);
    }
    else
    {
        return getErrorResult("The wallet address is not set.");
    }

    if(QString error = checkFeeInfo(paramsMap); !error.isEmpty())
    {
        return getErrorResult(error);
    }

    QString errorMessage;
    QJsonArray result = calculateChange(paramsMap, nodeUrl, errorMessage);
    if(!errorMessage.isEmpty()) return getErrorResult(errorMessage);

    QJsonDocument walletsDoc;

    resultObject.insert(Dap::JsonKeys::RESULT_KEY, result);
    addWeb3Result(resultObject, args);
    walletsDoc.setObject(resultObject);
    return walletsDoc.toJson();
}

QJsonArray DapGetWalletOutputsCommand::calculateChange(const QVariantMap &data, const QString &nodeUrl, QString& errorMessage)
{
    auto outputsReqeust = [nodeUrl](const QString& addr, const QString& net, const QString& token, const QString& amount) -> QByteArray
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

        auto result = QString::fromStdString(cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand_MAP(mapReq));
        return result.toUtf8();
    };

    QString addr_from    = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString net          = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token        = data.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString tokenNative  = data.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    QString amount       = data.value(Dap::KeysParam::AMOUNT).toString();
    QString fee          = data.value(Dap::KeysParam::FEE).toString();
    QString feeNet       = data.value(Dap::KeysParam::FEE_NET).toString();

    if(token.isEmpty())
    {
        errorMessage = "The token is specified";
        return {};
    }
    if(amount.isEmpty())
    {
        errorMessage = "The amount is specified";
        return {};
    }

    QByteArray changeTokenNative;
    QByteArray changeToken;

    if(tokenNative == token)
    {
        Dap::Coin coin_sumTxOuts(amount);
        auto coin = coin_sumTxOuts.toCoinsString();
        Dap::Coin coin_fee(fee.isEmpty() || fee == "0" ? "0.0" : fee);
        Dap::Coin coin_feeNet(feeNet.isEmpty() || feeNet == "0" ? "0.0" : feeNet);
        coin_sumTxOuts += coin_fee + coin_feeNet;
        QString sumTxOuts = coin_sumTxOuts.toCoinsString();

        changeTokenNative = walletOutputsProcessing(outputsReqeust(addr_from, net, tokenNative, sumTxOuts), sumTxOuts, tokenNative);

        return QJsonDocument::fromJson(changeTokenNative).array();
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

        return nativeTokenChangeArray;
    }
}

QByteArray DapGetWalletOutputsCommand::walletOutputsProcessing(const QByteArray& resultOutputs, const QString& amount , const QString& token, bool isNative)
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

static DapWorkerAutoRegistrar<DapGetWalletOutputsCommand> reg("DapGetWalletOutputsCommand");
