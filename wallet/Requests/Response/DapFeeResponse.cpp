#include "DapFeeResponse.h"
#include "DapRequestTypes.h"
#include "DapRequestBase.h"

#include <DapLogCpp/DapLog.h>
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>

#define LOG_TAG "DapFeeResponse"

NetworkSpace::FeeInfoStruct DapFeeResponse::getFee(const Dap::ParamMap& a_params)
{
    auto response = DapFeeRequest::requestToNode(a_params);
    auto request = getJsonResultDoc(response, "get fee");
    NetworkSpace::FeeInfoStruct result;

    auto testJsonBlock = [](bool expression, const std::string& message) -> bool
    {
        if(expression)
        {
            dapWarning() << "[getFee] The output of the node has changed or some kind of error has occurred. (" << message << ")";
            return false;
        }
        return true;
    };

    if(!testJsonBlock(request.result.isNull(), "the result block was not found"))
        return result;
    if(!testJsonBlock(!request.result.isArray(), "The block is no longer an array"))
        return result;

    DapJsonArray mainArray = request.result.toArray();
    if(!testJsonBlock(mainArray.isEmpty(), "the array is empty"))
        return result;

    DapJsonValue firstElemVal = mainArray.at(0);
    if(!firstElemVal.isObject())
        return result;

    DapJsonObject firstElem = firstElemVal.toObject();
    if(!testJsonBlock(!firstElem.contains("fees"), "the fees block is missing"))
        return result;

    DapJsonValue feesVal = firstElem.value("fees");
    if(!feesVal.isObject())
        return result;

    DapJsonObject fees = feesVal.toObject();
    if(!testJsonBlock(!fees.contains("network"), "the network block is missing"))
        return result;

    {
        DapJsonValue networkVal = fees.value("network");
        if(!networkVal.isObject())
            return result;
        DapJsonObject network = networkVal.toObject();

        if(!testJsonBlock(!network.contains("addr"), "the network addr block is missing"))
            return result;
        if(!testJsonBlock(!network.contains("balance"), "the network balance block is missing"))
            return result;
        if(!testJsonBlock(!network.contains("coins"), "the network coins block is missing"))
            return result;
        if(!testJsonBlock(!network.contains("ticker"), "the network ticker block is missing"))
            return result;

        result.netCoins = network.value("coins").toString();
        result.netDatoshi = network.value("balance").toString();
        result.netTicker = network.value("ticker").toString();
        result.netAddr = network.value("addr").toString();
    }

    if(!testJsonBlock(!fees.contains("validators"), "the validators block is missing"))
        return result;

    {
        DapJsonValue validatorsVal = fees.value("validators");
        if(!validatorsVal.isObject())
            return result;
        DapJsonObject validators = validatorsVal.toObject();

        auto getData = [&result, &testJsonBlock, &validators](const std::string& blockName) -> bool
        {
            DapJsonValue objVal = validators.value(blockName);
            if(!objVal.isObject())
                return false;
            DapJsonObject object = objVal.toObject();

            if(!testJsonBlock(!object.contains("balance"), "the validators balance block is missing"))
                return false;
            if(!testJsonBlock(!object.contains("coin"), "the validators coin block is missing"))
                return false;
            NetworkSpace::ValidatorItem item;
            item.coin = object.value("coin").toString();
            item.datoshi = object.value("balance").toString();
            result.validatorFeeList[blockName] = item;
            return true;
        };

        if(!testJsonBlock(!validators.contains("average"), "the validators average block is missing"))
            return result;
        getData("average");

        if(!testJsonBlock(!validators.contains("max"), "the validators balance block is missing"))
            return result;
        getData("max");

        if(!testJsonBlock(!validators.contains("median"), "the validators coins block is missing"))
            return result;
        getData("median");

        if(!testJsonBlock(!validators.contains("min"), "the validators ticker block is missing"))
            return result;
        getData("min");

        if(!testJsonBlock(!validators.contains("token"), "the validators addr block is missing"))
            return result;
        result.valTicker = validators.value("token").toString();
    }

    return result;
}
