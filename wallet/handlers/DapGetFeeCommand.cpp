#include "DapGetFeeCommand.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include "handlers/Requests/Response/DapFeeResponse.h"

DapGetFeeCommand::DapGetFeeCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapGetFeeCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap params = args.toMap();
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bool isWeb3 = params.contains(WEB3_KEY);
    QString errorMsg = "";

    QJsonObject feeNetworks;

    if(!network.isEmpty())
    {
        auto result = DapFeeResponse().getFee(params);

        QJsonObject objRes;
        QJsonObject objNet;

        if(isWeb3) objRes.insert("network", network);

        objNet.insert("fee_coins", result.netCoins);
        objNet.insert("fee_datoshi", result.netDatoshi);
        objNet.insert("fee_ticker", result.netTicker);
        objNet.insert("fee_addr", result.netAddr);

        objRes.insert("network_fee", objNet);

        QJsonObject objValidator;

        if(!result.validatorFeeList.contains("min") || !result.validatorFeeList.contains("max")
            || !result.validatorFeeList.contains("average") || !result.validatorFeeList.contains("median"))
        {
            errorMsg = "Error";
        }
        else
        {
            const auto& valList = result.validatorFeeList;
            objValidator.insert("min_fee_coins", valList["min"].coin);
            objValidator.insert("min_fee_datoshi", valList["min"].datoshi);
            objValidator.insert("max_fee_coins", valList["max"].coin);
            objValidator.insert("max_fee_datoshi", valList["max"].datoshi);

            QString average_fee_coins = valList["average"].coin;
            objValidator.insert("average_fee_coins", average_fee_coins == "0.0" ? "0.05" : average_fee_coins);
            objValidator.insert("average_fee_datoshi", average_fee_coins == "0.0" ? "50000000000000000" : valList["average"].datoshi);

            QString median_fee_coins = valList["median"].coin;
            objValidator.insert("median_fee_coins", median_fee_coins == "0.0" ? "0.05" : median_fee_coins);
            objValidator.insert("median_fee_datoshi", median_fee_coins == "0.0" ? "50000000000000000" : valList["median"].datoshi);

            objValidator.insert("fee_ticker", result.valTicker);
            objRes.insert("validator_fee", objValidator);

            feeNetworks.insert(network, objRes);
        }
    }
    else
    {
        errorMsg = "Error. No have argument Network";
    }

    QJsonObject resultObject;
    QJsonDocument resultDoc;

    if(!feeNetworks.isEmpty() && errorMsg.isEmpty())
    {
        resultObject.insert(RESULT_KEY, feeNetworks);

        if(isWeb3)
            addWeb3Result(resultObject, args);
    }
    else
    {
        if(isWeb3)
        {
            resultObject.insert(ERROR_KEY, errorMsg);
            resultObject.insert(RESULT_KEY, feeNetworks);
            addWeb3Result(resultObject, args);
        }
        else
        {
            resultObject.insert(RESULT_KEY, QString("Error"));
        }
    }

    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapGetFeeCommand> reg("DapGetFeeCommand");
