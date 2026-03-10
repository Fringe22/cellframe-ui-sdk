#include "DapListTokensResponse.h"
#include "DapRequestTypes.h"
#include "DapRequestBase.h"

#include <DapLogCpp/DapLog.h>
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>

#define LOG_TAG "DapListTokensResponse"

std::map<std::string, LedgerSpace::TokensData> DapListTokensResponse::getListTokens(const Dap::ParamMap& a_params)
{
    auto respondCommand = DapListTokensRequest::requestToNode(a_params);
    auto respondConvert = getJsonResultDoc(respondCommand, "ledger list coins");

    std::map<std::string, LedgerSpace::TokensData> result;

    if(!respondConvert.error.empty())
    {
        dapWarning() << respondConvert.error;
        return result;
    }

    if(!respondConvert.result.isArray())
        return result;

    DapJsonArray res = respondConvert.result.toArray();
    if(res.isEmpty())
        return result;

    DapJsonValue level0Val = res.at(0);
    if(!level0Val.isArray())
        return result;

    DapJsonArray level0 = level0Val.toArray();

    for(int t = 0; t < level0.size(); ++t)
    {
        DapJsonValue tokenObjVal = level0.at(t);
        if(!tokenObjVal.isObject())
            continue;

        DapJsonObject tokenObj = tokenObjVal.toObject();
        LedgerSpace::TokensData tokenData;

        std::string sigKey = "sig_pkeys";
        if(tokenObj.contains("signatures_public_keys"))
            sigKey = "signatures_public_keys";

        DapJsonValue signsVal = tokenObj.value(sigKey);
        if(signsVal.isArray())
        {
            std::string sizeKey = tokenObj.contains("bytes") ? "bytes" : "pkey_size";
            std::string hashKey = tokenObj.contains("hash") ? "hash" : "pkey_hash";

            DapJsonArray signsArray = signsVal.toArray();
            for(int s = 0; s < signsArray.size(); ++s)
            {
                DapJsonValue signObjVal = signsArray.at(s);
                if(!signObjVal.isObject()) continue;

                DapJsonObject signObj = signObjVal.toObject();
                LedgerSpace::StatusToken status;
                status.bytes = std::to_string(signObj.value(sizeKey).toInt());
                status.hash = signObj.value(hashKey).toString();
                status.signType = signObj.value("pkey_type").toString();

                tokenData.statusList.push_back(std::move(status));
            }
        }

        tokenData.tokenName = tokenObj.value("token_name").toString();

        std::string typeKey = "type";
        if(tokenObj.contains("subtype"))
            typeKey = "subtype";
        tokenData.type = tokenObj.value(typeKey).toString();

        // Handle both string and array formats for flags
        // Backend returns "NONE" as string, but other flags as JSON array like ["ALL_ALLOWED"]
        DapJsonValue flagsValue = tokenObj.value("flags");
        if(flagsValue.isArray())
        {
            DapJsonArray flagsArray = flagsValue.toArray();
            std::string flagsList;
            for(int i = 0; i < flagsArray.size(); ++i)
            {
                if(i > 0) flagsList += ", ";
                flagsList += flagsArray.at(i).toString();
            }
            tokenData.flags = flagsList;
        }
        else
        {
            tokenData.flags = flagsValue.toString();
        }

        tokenData.supplyCurrent = tokenObj.value("supply_current").toString();
        tokenData.supplyTotal = tokenObj.value("supply_total").toString();
        tokenData.decimals = tokenObj.value("decimals").toString();
        tokenData.tickerTokenFrom = tokenObj.value("ticker_token_from").toString();
        tokenData.emissionRate = tokenObj.value("emission_rate").toString();
        tokenData.totalEmission = std::to_string(tokenObj.value("total_emissions").toInt());

        std::string authValidKey = "auth_sig_valid";
        if(tokenObj.contains("auth_signs_valid"))
            authValidKey = "auth_signs_valid";
        tokenData.authValid = std::to_string(tokenObj.value(authValidKey).toInt());

        std::string authTotalKey = "auth_sig_total";
        if(tokenObj.contains("auth_signs_total"))
            authTotalKey = "auth_signs_total";
        tokenData.authTotal = std::to_string(tokenObj.value(authTotalKey).toInt());

        tokenData.descriprion = tokenObj.value("description").toString();

        result[tokenData.tokenName] = std::move(tokenData);
    }
    return result;
}
