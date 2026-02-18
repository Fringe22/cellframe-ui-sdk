#include "DapNetworkStatusResponse.h"
#include "DapRequestTypes.h"
#include "DapRequestBase.h"

#include <DapLogCpp/DapLog.h>
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>

#include <cmath>
#include <cstdlib>
#include <cstring>

#define LOG_TAG "DapNetworkStatusResponse"

static bool checkContains(const DapJsonObject& obj, const std::string& key, const char* commentForLog)
{
    if(!obj.contains(key))
    {
        dapWarning() << "There are problems in the output. The parameter with the key '" << key << "' was not found in the response.";
        return false;
    }
    return true;
}

static double getChainPercent(const DapJsonObject& obj, const std::string& chain)
{
    double chainPercent = 0.0;
    DapJsonValue chainVal = obj.value(chain);
    if(!chainVal.isObject())
    {
        dapDebug() << "No have key of chain with name: " << chain;
        return chainPercent;
    }
    DapJsonObject chainObj = chainVal.toObject();
    std::string statusVal = chainObj.value("status").toString();
    if(!statusVal.empty())
    {
        if(statusVal == "synced")
            chainPercent = 100.0;
        else if(statusVal == "not synced")
            chainPercent = 0.0;
        else
        {
            if(chainObj.contains("percent"))
            {
                std::string p = chainObj.value("percent").toString();
                while(!p.empty() && (p.back() == '%' || p.back() == ' ')) p.pop_back();
                size_t start = p.find_first_not_of(" \t");
                if(start != std::string::npos)
                    p = p.substr(start);
                if(!p.empty())
                {
                    char* end = nullptr;
                    chainPercent = strtod(p.c_str(), &end);
                    if(end && *end)
                        dapDebug() << "Value of 'percent' is not a number: " << p;
                }
            }
            else
            {
                dapDebug() << "No have key 'percent' in the chain: " << chain;
            }
        }
    }
    else
    {
        dapDebug() << "No have key of chain with name: " << chain;
    }
    return chainPercent;
}

NetworkSpace::NetworkStatus DapNetworkStatusResponse::getNetworkStatus(const Dap::ParamMap& a_params, std::string* errorMessage)
{
    NetworkSpace::NetworkStatus result;

    auto respondCommand = DapNetworkStatusRequest::requestToNode(a_params);
    auto respond = getJsonResultDoc(respondCommand, "net get status");

    auto setErrorMessage = [&](const std::string& message)
    {
        if(errorMessage)
            *errorMessage = message;
    };

    if(respond.result.isNull())
    {
        setErrorMessage(std::string("Error. ") + respond.error);
        return result;
    }

    if(!respond.result.isArray())
    {
        setErrorMessage(std::string("Error. ") + respond.error);
        return result;
    }

    DapJsonArray resultArr = respond.result.toArray();
    if(resultArr.isEmpty())
    {
        setErrorMessage(std::string("Error. ") + respond.error);
        return result;
    }

    DapJsonValue resultObjVal = resultArr.at(0);
    if(!resultObjVal.isObject())
    {
        setErrorMessage(std::string("Error. ") + respond.error);
        return result;
    }

    DapJsonObject resultObj = resultObjVal.toObject();

    if(!resultObj.contains("status"))
    {
        setErrorMessage(std::string("Error. ") + respond.error);
        return result;
    }

    DapJsonValue statusVal = resultObj.value("status");
    if(!statusVal.isObject())
    {
        setErrorMessage(std::string("Error. ") + respond.error);
        return result;
    }

    DapJsonObject statusObj = statusVal.toObject();

    if(checkContains(statusObj, "net", "DapNetworkStatusResponse"))
        result.network = statusObj.value("net").toString();

    if(checkContains(statusObj, "current_addr", "DapNetworkStatusResponse"))
        result.currentAddress = statusObj.value("current_addr").toString();

    if(checkContains(statusObj, "links", "DapNetworkStatusResponse"))
    {
        DapJsonValue linksVal = statusObj.value("links");
        if(linksVal.isObject())
        {
            DapJsonObject linksObj = linksVal.toObject();
            if(checkContains(linksObj, "active", "DapNetworkStatusResponse"))
                result.activeLinks = std::to_string(linksObj.value("active").toInt());
            if(checkContains(linksObj, "required", "DapNetworkStatusResponse"))
                result.totalLinks = std::to_string(linksObj.value("required").toInt());
        }
    }

    if(checkContains(statusObj, "states", "DapNetworkStatusResponse"))
    {
        DapJsonValue statesVal = statusObj.value("states");
        if(statesVal.isObject())
        {
            DapJsonObject statesObj = statesVal.toObject();
            if(checkContains(statesObj, "current", "DapNetworkStatusResponse"))
                result.currantState = statesObj.value("current").toString();
            if(checkContains(statesObj, "target", "DapNetworkStatusResponse"))
                result.targetState = statesObj.value("target").toString();
        }
    }

    if(checkContains(statusObj, "processed", "DapNetworkStatusResponse"))
    {
        double summPercent = 0.0;
        DapJsonValue syncVal = statusObj.value("processed");
        if(syncVal.isObject())
        {
            DapJsonObject syncObj = syncVal.toObject();
            if(checkContains(syncObj, "main", "DapNetworkStatusResponse") && checkContains(syncObj, "zerochain", "DapNetworkStatusResponse"))
            {
                double mainPercent = getChainPercent(syncObj, "main");
                double zeroPercent = getChainPercent(syncObj, "zerochain");
                summPercent = mainPercent * 0.5 + zeroPercent * 0.5;
            }
            else
            {
                dapDebug() << "No have keys with name of chains";
            }
        }
        result.syncPercent = std::to_string(static_cast<int>(std::round(summPercent)));
    }

    if(result.targetState.empty() || result.currantState.empty() || result.currentAddress.empty() || result.network.empty())
    {
        setErrorMessage("There are problems in the output");
        dapWarning() << "There are problems in the output";
    }

    return result;
}
