#include "DapWalletInfoResponse.h"
#include "DapRequestTypes.h"
#include "DapRequestBase.h"
#include <DapLogCpp/DapLog.h>

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>

#define LOG_TAG "DapWalletInfoResponse"

DapWalletSpace::WalletInfoType DapWalletInfoResponse::getWalletInfo(const Dap::ParamMap& a_params)
{
    DapWalletSpace::WalletInfoType result;
    DapWalletSpace::BalanceType token;

    auto respondInfo = DapWalletInfoRequest::requestToNode(a_params);
    auto resultJson = getJsonResultDoc(respondInfo, "wallet info");

    if(resultJson.result.isNull() || !resultJson.result.isArray())
    {
        dapWarning() << "[DapWalletInfoResponse] the node output has been changed.";
        return result;
    }
    DapJsonArray res = resultJson.result.toArray();
    if(res.isEmpty())
    {
        dapWarning() << "[DapWalletInfoResponse] the node output has been changed.";
        return result;
    }
    DapJsonValue firstElem = res.at(0);
    if(!firstElem.isArray())
    {
        dapWarning() << "[DapWalletInfoResponse] the node output has been changed.";
        return result;
    }
    DapJsonArray innerArr = firstElem.toArray();
    if(innerArr.isEmpty())
    {
        dapWarning() << "[DapWalletInfoResponse] the node output has been changed.";
        return result;
    }
    DapJsonValue innerFirst = innerArr.at(0);
    if(!innerFirst.isObject())
    {
        dapWarning() << "[DapWalletInfoResponse] the node output has been changed.";
        return result;
    }
    DapJsonObject resultObject = innerFirst.toObject();

    result.walletName = resultObject.value("wallet").toString();
    result.address = resultObject.value("addr").toString();
    result.networkName = resultObject.value("network").toString();
    result.walletSignType = resultObject.value("signs").toString();

    DapJsonValue tokensVal = resultObject.value("tokens");
    if(tokensVal.isArray())
    {
        DapJsonArray tokensArray = tokensVal.toArray();
        for(int i = 0; i < tokensArray.size(); ++i)
        {
            DapJsonValue itemVal = tokensArray.at(i);
            if(!itemVal.isObject())
                continue;

            DapJsonObject item = itemVal.toObject();

            token.coins = item.value("coins").toString();
            token.datoshi = item.value("datoshi").toString();

            DapJsonValue tokenObjVal = item.value("token");
            if(tokenObjVal.isObject())
            {
                DapJsonObject tokenObj = tokenObjVal.toObject();
                std::string ticker = tokenObj.value("ticker").toString();
                if(!ticker.empty())
                    token.token = ticker;
                else
                    dapWarning() << "The ticker was not found";

                std::string description = tokenObj.value("description").toString();
                if(!description.empty())
                    token.description = description;
                else
                    dapWarning() << "The description was not found";
            }

            if(!token.token.empty() && !token.coins.empty() && !token.datoshi.empty())
            {
                result.tokenList.push_back(token);
                token = DapWalletSpace::BalanceType{};
            }
            else
            {
                dapWarning() << "There are problems when parsing tokens";
            }
        }
    }
    return result;
}
