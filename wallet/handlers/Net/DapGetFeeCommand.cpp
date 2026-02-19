#include "DapGetFeeCommand.h"
#include "Response/DapFeeResponse.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetFeeCommand"

DapGetFeeCommand::DapGetFeeCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetFeeCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject p = params;
    p.insert(Dap::KeysParam::NODE_URL, nodeUrl());

    std::string network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string errorMsg;

    DapJsonObject feeNetworks;

    if(!network.empty())
    {
        auto result = DapFeeResponse().getFee(Dap::jsonObjectToParamMap(p));

        DapJsonObject objNet;
        objNet.insert(Dap::FeeKeys::FEE_COINS, result.netCoins);
        objNet.insert(Dap::FeeKeys::FEE_DATOSHI, result.netDatoshi);
        objNet.insert(Dap::FeeKeys::FEE_TICKER, result.netTicker);
        objNet.insert(Dap::FeeKeys::FEE_ADDR, result.netAddr);

        DapJsonObject objRes;
        objRes.insert(Dap::FeeKeys::NETWORK_FEE, DapJsonValue(objNet));

        if(result.validatorFeeList.find("min") == result.validatorFeeList.end()
            || result.validatorFeeList.find("max") == result.validatorFeeList.end()
            || result.validatorFeeList.find("average") == result.validatorFeeList.end()
            || result.validatorFeeList.find("median") == result.validatorFeeList.end())
        {
            errorMsg = "Error";
        }
        else
        {
            const auto& valList = result.validatorFeeList;
            DapJsonObject objValidator;
            objValidator.insert(Dap::FeeKeys::MIN_FEE_COINS, valList.at("min").coin);
            objValidator.insert(Dap::FeeKeys::MIN_FEE_DATOSHI, valList.at("min").datoshi);
            objValidator.insert(Dap::FeeKeys::MAX_FEE_COINS, valList.at("max").coin);
            objValidator.insert(Dap::FeeKeys::MAX_FEE_DATOSHI, valList.at("max").datoshi);

            std::string average_fee_coins = valList.at("average").coin;
            objValidator.insert(Dap::FeeKeys::AVERAGE_FEE_COINS, average_fee_coins == "0.0" ? "0.05" : average_fee_coins);
            objValidator.insert(Dap::FeeKeys::AVERAGE_FEE_DATOSHI, average_fee_coins == "0.0" ? "50000000000000000" : valList.at("average").datoshi);

            std::string median_fee_coins = valList.at("median").coin;
            objValidator.insert(Dap::FeeKeys::MEDIAN_FEE_COINS, median_fee_coins == "0.0" ? "0.05" : median_fee_coins);
            objValidator.insert(Dap::FeeKeys::MEDIAN_FEE_DATOSHI, median_fee_coins == "0.0" ? "50000000000000000" : valList.at("median").datoshi);

            objValidator.insert(Dap::FeeKeys::FEE_TICKER, result.valTicker);
            objRes.insert(Dap::FeeKeys::VALIDATOR_FEE, DapJsonValue(objValidator));

            feeNetworks.insert(network, DapJsonValue(objRes));
        }
    }
    else
    {
        errorMsg = "Error. No have argument Network";
    }

    DapJsonObject resultObject;
    if(!feeNetworks.keys().empty() && errorMsg.empty())
    {
        resultObject.insert(RESULT_KEY, DapJsonValue(feeNetworks));
    }
    else
    {
        resultObject.insert(RESULT_KEY, DapJsonValue(std::string("Error")));
    }

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetFeeCommand, "network")
