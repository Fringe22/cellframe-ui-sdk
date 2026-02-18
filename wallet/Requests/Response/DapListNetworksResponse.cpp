#include "DapListNetworksResponse.h"
#include "DapRequestTypes.h"
#include "DapRequestBase.h"
#include <DapLogCpp/DapLog.h>

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>

#define LOG_TAG "DapListNetworksResponse"

std::vector<std::string> DapListNetworksResponse::getListNetworks(const Dap::ParamMap& a_params)
{
    auto respondVar = DapListNetworksRequest::requestToNode(a_params);
    auto respond = getJsonResultDoc(respondVar, "net list");

    if(!respond.error.empty())
    {
        dapWarning() << "[DapListNetworksResponse] Get net list. Error:" << respond.error;
        return {};
    }

    if(!respond.result.isArray())
        return {};

    DapJsonArray resultArr = respond.result.toArray();
    if(resultArr.isEmpty())
        return {};

    DapJsonValue firstElem = resultArr.at(0);
    if(!firstElem.isObject())
        return {};

    DapJsonObject firstObj = firstElem.toObject();
    DapJsonValue networksVal = firstObj.value("networks");
    if(!networksVal.isArray())
        return {};

    DapJsonArray networksArray = networksVal.toArray();
    std::vector<std::string> listNetworks;
    for(int i = 0; i < networksArray.size(); ++i)
    {
        std::string s = networksArray.at(i).toString();
        if(!s.empty())
            listNetworks.push_back(s);
    }
    return listNetworks;
}
