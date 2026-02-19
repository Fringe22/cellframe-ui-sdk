#include "DapGetXchangeTokenPriceHistory.h"
#include "Helpers/DapRequestTypes.h"
#include "RequestValidator/Xchange/DapXchangeTokenPairHistoryRequest.h"
#include "Requests/DapRequestBase.h"
#include "Factory/CommandRegistration.h"
#include "DapCoin.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <cmath>
#include <ctime>
#include <chrono>
#include <algorithm>
#include <cstdlib>

#define LOG_TAG "DapGetXchangeTokenPriceHistory"

DapGetXchangeTokenPriceHistory::DapGetXchangeTokenPriceHistory(const std::string& name)
    : DapAbstractCommand(name)
{
}

static int64_t parseRfc2822ToMs(const std::string& dateStr)
{
    struct tm tm = {};
    const char* rest = strptime(dateStr.c_str(), "%a, %d %b %Y %H:%M:%S", &tm);
    if(rest && (*rest == ' ' || *rest == '\0'))
    {
        std::time_t t = timegm(&tm);
        return static_cast<int64_t>(t) * 1000;
    }
    return 0;
}

static bool isValidRateStr(const std::string& s)
{
    if(s.empty() || s == "0.0" || s == "0" || s == "nan" || s == "inf" || s == "-")
        return false;
    std::string lower = s;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    if(lower == "nan" || lower.find("inf") != std::string::npos)
        return false;
    char* end = nullptr;
    double v = std::strtod(s.c_str(), &end);
    return (end && *end == '\0' && v > 0.0 && std::isfinite(v));
}

DapJsonValue DapGetXchangeTokenPriceHistory::executeCommand(const DapJsonObject& params)
{
    std::string currentNodeUrl = nodeUrl();
    std::string network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string tokenFrom = params.value(Dap::KeysParam::TOKEN_FROM).toString();
    std::string tokenTo = params.value(Dap::KeysParam::TOKEN_TO).toString();

    DapJsonArray arrHistory;

    auto updateHistoryList = [&](const std::string& tFrom, const std::string& tTo, bool isContrary = false)
    {
        Dap::ParamMap request = {
            {Dap::KeysParam::NETWORK_NAME, network},
            {Dap::KeysParam::NODE_URL, currentNodeUrl},
            {Dap::KeysParam::TOKEN_FROM, tFrom},
            {Dap::KeysParam::TOKEN_TO, tTo}
        };
        auto resultJson = DapXchangeTokenPairHistoryRequest(operationContext()).requestToNode(request);
        auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetXchangeTokenPriceHistory get pair list");

        DapJsonValue resultValue = resultStruct.result;
        if(resultValue.isNull() || !resultValue.isArray())
        {
            dapWarning() << "[" LOG_TAG "] Unknown problem";
            return;
        }

        DapJsonArray level1 = resultValue.toArray();
        if(level1.isEmpty())
        {
            return;
        }

        DapJsonArray orderArray;
        if(level1.at(0).isArray())
        {
            orderArray = level1.at(0).toArray();
        }
        else if(level1.at(0).isObject())
        {
            orderArray = level1;
        }
        else
        {
            dapWarning() << "[" LOG_TAG "] unexpected format";
            return;
        }

        for(int i = 0; i < orderArray.size(); ++i)
        {
            DapJsonObject itemObject = orderArray.at(i).toObject();

            if(itemObject.contains("limit") || !itemObject.contains("changed_coins"))
            {
                continue;
            }
            if(!itemObject.contains("hash") || !itemObject.contains("rate") || !itemObject.contains("ts_created"))
            {
                dapWarning() << "[" LOG_TAG "] Structure or keys have changed.";
                continue;
            }

            std::string hash = itemObject.value("hash").toString();
            std::string rate;
            std::string dateStr = itemObject.value("ts_created").toString();
            int64_t dateToSecs = parseRfc2822ToMs(dateStr);
            std::string time = std::to_string(dateToSecs);

            if(!isContrary)
            {
                rate = itemObject.value("rate").toString();
            }
            else
            {
                std::string rateStr = itemObject.value("rate").toString();
                if(!isValidRateStr(rateStr))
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
                        dapWarning() << "[" LOG_TAG "] Exception in Dap::Coin division";
                        rate = "0.0";
                    }
                }
            }

            DapJsonObject rateObject;
            rateObject.insert("rate", DapJsonValue(rate));
            rateObject.insert("time", DapJsonValue(time));
            rateObject.insert("date", DapJsonValue(dateStr));
            rateObject.insert("hash", DapJsonValue(hash));
            arrHistory.append(DapJsonValue(rateObject));
        }
    };

    updateHistoryList(tokenFrom, tokenTo);
    updateHistoryList(tokenTo, tokenFrom, true);

    DapJsonObject resultObject;
    resultObject.insert("history", DapJsonValue(arrHistory));
    resultObject.insert(Dap::KeysParam::TOKEN_FROM, DapJsonValue(tokenFrom));
    resultObject.insert(Dap::KeysParam::TOKEN_TO, DapJsonValue(tokenTo));
    resultObject.insert(Dap::KeysParam::NETWORK_NAME, DapJsonValue(network));

    DapJsonObject outputObj;
    outputObj.insert(RESULT_KEY, DapJsonValue(resultObject));
    return DapJsonValue(outputObj);
}

REGISTER_COMMAND_READ(DapGetXchangeTokenPriceHistory, "history")
