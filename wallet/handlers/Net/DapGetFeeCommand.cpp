#include "DapGetFeeCommand.h"
#include "Response/DapFeeResponse.h"
#include "Factory/CommandRegistration.h"

DapGetFeeCommand::DapGetFeeCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetFeeCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap params = args.toMap();
    // Add nodeUrl from operation context for request routing
    params[Dap::KeysParam::NODE_URL] = nodeUrl();
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString errorMsg = "";

    QJsonObject feeNetworks;

    if(!network.isEmpty())
    {
        auto result = DapFeeResponse().getFee(params);

        QJsonObject objRes;
        QJsonObject objNet;

        objNet.insert(Dap::FeeKeys::FEE_COINS, result.netCoins);
        objNet.insert(Dap::FeeKeys::FEE_DATOSHI, result.netDatoshi);
        objNet.insert(Dap::FeeKeys::FEE_TICKER, result.netTicker);
        objNet.insert(Dap::FeeKeys::FEE_ADDR, result.netAddr);

        objRes.insert(Dap::FeeKeys::NETWORK_FEE, objNet);

        QJsonObject objValidator;

        if(!result.validatorFeeList.contains("min") || !result.validatorFeeList.contains("max")
            || !result.validatorFeeList.contains("average") || !result.validatorFeeList.contains("median"))
        {
            errorMsg = "Error";
        }
        else
        {
            const auto& valList = result.validatorFeeList;
            objValidator.insert(Dap::FeeKeys::MIN_FEE_COINS, valList["min"].coin);
            objValidator.insert(Dap::FeeKeys::MIN_FEE_DATOSHI, valList["min"].datoshi);
            objValidator.insert(Dap::FeeKeys::MAX_FEE_COINS, valList["max"].coin);
            objValidator.insert(Dap::FeeKeys::MAX_FEE_DATOSHI, valList["max"].datoshi);

            QString average_fee_coins = valList["average"].coin;
            objValidator.insert(Dap::FeeKeys::AVERAGE_FEE_COINS, average_fee_coins == "0.0" ? "0.05" : average_fee_coins);
            objValidator.insert(Dap::FeeKeys::AVERAGE_FEE_DATOSHI, average_fee_coins == "0.0" ? "50000000000000000" : valList["average"].datoshi);

            QString median_fee_coins = valList["median"].coin;
            objValidator.insert(Dap::FeeKeys::MEDIAN_FEE_COINS, median_fee_coins == "0.0" ? "0.05" : median_fee_coins);
            objValidator.insert(Dap::FeeKeys::MEDIAN_FEE_DATOSHI, median_fee_coins == "0.0" ? "50000000000000000" : valList["median"].datoshi);

            objValidator.insert(Dap::FeeKeys::FEE_TICKER, result.valTicker);
            objRes.insert(Dap::FeeKeys::VALIDATOR_FEE, objValidator);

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
    }
    else
    {
        resultObject.insert(RESULT_KEY, QString("Error"));
    }

    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapGetFeeCommand, "network")
