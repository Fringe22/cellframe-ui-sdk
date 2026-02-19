#include "DapGetXchangeTokenPriceAverage.h"
#include "Helpers/DapRequestTypes.h"
#include "Response/DapXchangeAverageResponse.h"
#include "Factory/CommandRegistration.h"
#include "DapCoin.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <cmath>
#include <cstdlib>
#include <algorithm>

#define LOG_TAG "DapGetXchangeTokenPriceAverage"

DapGetXchangeTokenPriceAverage::DapGetXchangeTokenPriceAverage(const std::string& name)
    : DapAbstractCommand(name)
{
}

static bool isValidRate(const std::string& rateStr)
{
    if(rateStr.empty() || rateStr == "0.0" || rateStr == "0" || rateStr == "nan" || rateStr == "inf" ||
       rateStr == "-")
    {
        return false;
    }
    std::string lower = rateStr;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    if(lower == "nan" || lower.find("inf") != std::string::npos)
    {
        return false;
    }
    char* end = nullptr;
    double val = std::strtod(rateStr.c_str(), &end);
    return (end && *end == '\0' && val > 0.0 && std::isfinite(val));
}

DapJsonValue DapGetXchangeTokenPriceAverage::executeCommand(const DapJsonObject& params)
{
    std::string network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string tokenFrom = params.value(Dap::KeysParam::TOKEN_FROM).toString();
    std::string tokenTo = params.value(Dap::KeysParam::TOKEN_TO).toString();

    Dap::ParamMap request = Dap::jsonObjectToParamMap(params);
    Dap::ParamMap reverseRequest = request;
    reverseRequest[Dap::KeysParam::TOKEN_FROM] = tokenTo;
    reverseRequest[Dap::KeysParam::TOKEN_TO] = tokenFrom;

    auto firstData = DapXchangeAverageResponse().getXchangeAverage(request);
    auto secondData = DapXchangeAverageResponse().getXchangeAverage(reverseRequest);

    if(firstData.second.empty() || secondData.second.empty())
    {
        return DapJsonValue();
    }

    int64_t firstTime = firstData.first;
    int64_t secondTime = secondData.first;

    std::string rate;
    std::string time;

    if(firstTime > secondTime)
    {
        rate = firstData.second;
        time = std::to_string(firstData.first);
    }
    else
    {
        std::string rateStr = secondData.second;

        if(!isValidRate(rateStr))
        {
            rate = "0.0";
        }
        else
        {
            try
            {
                Dap::Coin oneVal("1.0");
                Dap::Coin priceVal(rateStr);
                rate = (oneVal / priceVal).toCoinsString();
            }
            catch(...)
            {
                dapWarning() << "[" LOG_TAG "] Exception in Dap::Coin division with rate:" << rateStr;
                rate = "0.0";
            }
        }
        time = std::to_string(secondData.first);
    }

    DapJsonObject obj;
    obj.insert(Dap::KeysParam::TOKEN_FROM, DapJsonValue(tokenFrom));
    obj.insert(Dap::KeysParam::TOKEN_TO, DapJsonValue(tokenTo));
    obj.insert(Dap::KeysParam::NETWORK_NAME, DapJsonValue(network));
    obj.insert("rate", DapJsonValue(rate));
    obj.insert("time", DapJsonValue(time));

    DapJsonObject resultObj;
    resultObj.insert(RESULT_KEY, DapJsonValue(obj));
    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapGetXchangeTokenPriceAverage, "exchange")
