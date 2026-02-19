#include "DapGetWalletOutputsCommand.h"
#include "CellframeNode.h"
#include "DapCoin.h"
#include "DapWalletInterface.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

#define DEBUG qDebug() << "[DapGetWalletOutputsCommand] "
#define WARNING qWarning() << "[DapGetWalletOutputsCommand] "

DapGetWalletOutputsCommand::DapGetWalletOutputsCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetWalletOutputsCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject paramsCopy = params;
    std::string feeError = checkFeeInfo(paramsCopy);
    if(!feeError.empty())
    {
        DapJsonObject errorObj;
        errorObj.insert("message", DapJsonValue(feeError));
        DapJsonObject resultObject;
        resultObject.insert(ERROR_KEY, DapJsonValue(errorObj));
        return DapJsonValue(resultObject);
    }

    QVariantMap paramsMap = Dap::toQVariantMap(paramsCopy);
    QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletPath = paramsMap.value(Dap::KeysParam::WALLET_PATH).toString();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString currentNodeUrl = QString::fromStdString(nodeUrl());

    if(walletName.isEmpty())
    {
        DapJsonObject resultObject;
        resultObject.insert(ERROR_KEY, DapJsonValue(std::string("The wallet name is specified")));
        return DapJsonValue(resultObject);
    }
    if(walletPath.isEmpty())
    {
        DapJsonObject resultObject;
        resultObject.insert(ERROR_KEY,
            DapJsonValue(("The " + walletName + " wallet is not supported.").toStdString()));
        return DapJsonValue(resultObject);
    }
    if(network.isEmpty())
    {
        DapJsonObject resultObject;
        resultObject.insert(ERROR_KEY, DapJsonValue(std::string("The network is specified")));
        return DapJsonValue(resultObject);
    }
    if(currentNodeUrl.isEmpty())
    {
        DapJsonObject resultObject;
        resultObject.insert(ERROR_KEY, DapJsonValue(std::string("The nodeUrl is specified")));
        return DapJsonValue(resultObject);
    }

    unsigned int res = 0;
    QString address = QString::fromStdString(DapWalletInterface::getWalletAddress(
        walletName.toStdString(), walletPath.toStdString(), network.toStdString(), res));
    if(!address.isEmpty())
    {
        paramsMap.insert(Dap::KeysParam::WALLET_ADDRESS, address);
    }
    else
    {
        DapJsonObject resultObject;
        resultObject.insert(ERROR_KEY, DapJsonValue(std::string("The wallet address is not set.")));
        return DapJsonValue(resultObject);
    }

    QString errorMessage;
    DapJsonArray result = calculateChange(paramsMap, currentNodeUrl, errorMessage);
    if(!errorMessage.isEmpty())
    {
        DapJsonObject resultObject;
        resultObject.insert(ERROR_KEY, DapJsonValue(errorMessage.toStdString()));
        return DapJsonValue(resultObject);
    }

    DapJsonObject resultObject;
    resultObject.insert(Dap::JsonKeys::RESULT_KEY, DapJsonValue(result));
    return DapJsonValue(resultObject);
}

DapJsonArray DapGetWalletOutputsCommand::calculateChange(const QVariantMap& data,
                                                         const QString& nodeUrl,
                                                         QString& errorMessage)
{
    auto outputsRequest = [nodeUrl](const QString& addr, const QString& net,
                                    const QString& token, const QString& amount) -> QByteArray
    {
        QJsonObject args;
        args.insert(Dap::KeysParam::ADDR, addr);
        args.insert(Dap::KeysParam::NET, net);
        args.insert(Dap::KeysParam::TOKEN_TICKER, token);
        args.insert(Dap::KeysParam::VALUE, amount);
        QJsonDocument doc(args);

        std::map<std::string, std::string> mapReq;
        mapReq["method"] = "wallet";
        mapReq["subcommand"] = "outputs";
        mapReq["arguments"] = doc.toJson().toStdString();

        auto result = QString::fromStdString(
            cellframe_node::getCellframeNodeInterface(nodeUrl.toStdString())->nodeCommand_MAP(mapReq));
        return result.toUtf8();
    };

    QString addr_from = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString net = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString token = data.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString tokenNative = data.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    QString amount = data.value(Dap::KeysParam::AMOUNT).toString();
    QString fee = data.value(Dap::KeysParam::FEE).toString();
    QString feeNet = data.value(Dap::KeysParam::FEE_NET).toString();

    if(token.isEmpty())
    {
        errorMessage = "The token is specified";
        return DapJsonArray();
    }
    if(amount.isEmpty())
    {
        errorMessage = "The amount is specified";
        return DapJsonArray();
    }

    QByteArray changeTokenNative;
    QByteArray changeToken;

    if(tokenNative == token)
    {
        Dap::Coin coin_sumTxOuts(amount.toStdString());
        Dap::Coin coin_fee((fee.isEmpty() || fee == "0" ? QString("0.0") : fee).toStdString());
        Dap::Coin coin_feeNet((feeNet.isEmpty() || feeNet == "0" ? QString("0.0") : feeNet).toStdString());
        coin_sumTxOuts += coin_fee + coin_feeNet;
        QString sumTxOuts = QString::fromStdString(coin_sumTxOuts.toCoinsString());

        changeTokenNative = walletOutputsProcessing(
            outputsRequest(addr_from, net, tokenNative, sumTxOuts), sumTxOuts, tokenNative);

        QJsonDocument doc = QJsonDocument::fromJson(changeTokenNative);
        DapJsonArray arr;
        for(const QJsonValue& v : doc.array())
        {
            arr.append(Dap::toJsonValue(v.toVariant()));
        }
        return arr;
    }
    else
    {
        Dap::Coin coin_sumFees("0.0");
        Dap::Coin coin_fee((fee.isEmpty() || fee == "0" ? QString("0.0") : fee).toStdString());
        Dap::Coin coin_feeNet((feeNet.isEmpty() || feeNet == "0" ? QString("0.0") : feeNet).toStdString());
        coin_sumFees = coin_fee + coin_feeNet;
        QString sumFees = QString::fromStdString(coin_sumFees.toCoinsString());

        changeTokenNative = walletOutputsProcessing(
            outputsRequest(addr_from, net, tokenNative, sumFees), sumFees, tokenNative, false);
        changeToken = walletOutputsProcessing(
            outputsRequest(addr_from, net, token, amount), amount, token, false);

        QJsonArray nativeTokenChangeArray = QJsonDocument::fromJson(changeTokenNative).array();
        QJsonArray tokenChangeArray = QJsonDocument::fromJson(changeToken).array();

        DapJsonArray arr;
        for(const QJsonValue& v : nativeTokenChangeArray)
        {
            arr.append(Dap::toJsonValue(v.toVariant()));
        }
        for(const QJsonValue& v : tokenChangeArray)
        {
            arr.append(Dap::toJsonValue(v.toVariant()));
        }
        return arr;
    }
}

QByteArray DapGetWalletOutputsCommand::walletOutputsProcessing(const QByteArray& resultOutputs,
                                                               const QString& amount,
                                                               const QString& token,
                                                               bool isNative)
{
    QJsonDocument doc = QJsonDocument::fromJson(resultOutputs);
    QJsonObject obj = doc.object();
    QJsonObject resultObj;

    if(obj["result"].isObject())
    {
        QJsonObject resultObjInner = obj["result"].toObject();
        resultObj = resultObjInner["result"].toObject();
    }
    else if(obj["result"].isArray())
    {
        QJsonArray resultArr = obj["result"].toArray();
        QJsonValue item = resultArr.first().toArray().first();
        resultObj = item.toObject();
    }
    else
    {
        qWarning() << "Error. Don't parse wallet outputs. RcvData:" << resultOutputs;
        return QByteArray();
    }

    if(!resultObj.contains("outs") || !resultObj["outs"].isArray())
    {
        qWarning() << "Error. Empty outs. RcvData:" << resultOutputs;
        return QByteArray();
    }

    QJsonArray resultArray;
    QString sumOuts = resultObj["total_value_coins"].toString();
    QString sumOutsDatoshi = resultObj["total_value_datoshi"].toString();
    QString addr = resultObj["wallet_addr"].toString();

    for(const auto& item : resultObj["outs"].toArray())
    {
        QJsonObject objOut = item.toObject();
        QJsonObject outObj;
        outObj.insert(Dap::KeysParam::TYPE_TX, "in");
        outObj.insert(Dap::KeysParam::PREV_HASH, objOut[Dap::KeysParam::PREV_HASH].toString());
        outObj.insert(Dap::KeysParam::OUT_PREV_IDX, objOut[Dap::KeysParam::OUT_PREV_IDX].toInt());
        resultArray.append(outObj);
    }

    if(!sumOuts.isEmpty() && sumOuts != "0.0")
    {
        Dap::Coin coin_sumTxOuts(amount.toStdString());
        Dap::Coin coin_sumOuts(sumOuts.toStdString());
        Dap::Coin coin_change("0.0");

        coin_change = coin_sumOuts - coin_sumTxOuts;

        QString valueChange = QString::fromStdString(coin_change.toCoinsString());

        QJsonObject changeObject;
        changeObject.insert(Dap::KeysParam::TYPE_TX, isNative ? "out" : "out_ext");
        changeObject.insert(Dap::KeysParam::VALUE, valueChange);
        changeObject.insert(Dap::KeysParam::ADDR, addr);
        changeObject.insert(Dap::KeysParam::TOKEN_TICKER, token);

        resultArray.append(changeObject);
    }

    QJsonDocument docResult(resultArray);
    return docResult.toJson();
}

REGISTER_COMMAND_READ(DapGetWalletOutputsCommand, "wallet")
