#include "DapGetNetworksStateCommand.h"
#include "Response/DapListNetworksResponse.h"
#include "Response/DapNetworkStatusResponse.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <cstdlib>

#define LOG_TAG "DapGetNetworksStateCommand"

const std::map<std::string, std::string> DapGetNetworksStateCommand::s_stateStrings = {
    {"NET_STATE_OFFLINE", "OFFLINE"},
    {"NET_STATE_ONLINE", "ONLINE"},
    {"NET_STATE_LINKS_PREPARE", "LINKS PREPARE"},
    {"NET_STATE_LINKS_ESTABLISHED", "LINKS ESTABLISHED"},
    {"NET_STATE_LINKS_CONNECTING", "LINKS CONNECTING"},
    {"NET_STATE_SYNC_CHAINS", "SYNC CHAINS"},
    {"NET_STATE_SYNC_GDB", "SYNC GDB"},
    {"NET_STATE_ADDR_REQUEST", "ADDR REQUEST"},
    {"UNDEFINED", "ERROR"}
};

DapGetNetworksStateCommand::DapGetNetworksStateCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetNetworksStateCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject p = params;
    p.insert(Dap::KeysParam::NODE_URL, nodeUrl());

    std::string net = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    DapJsonArray netListVal = params.value(Dap::KeysParam::NETWORK_LIST).toArray();

    std::string currentNodeUrl = nodeUrl();
    std::vector<std::string> listNetworks;
    std::string errorMsg;
    DapJsonArray netArr;

    if(!net.empty())
    {
        listNetworks.push_back(net);
    }
    else if(!netListVal.isEmpty())
    {
        for(int i = 0; i < netListVal.size(); ++i)
        {
            listNetworks.push_back(netListVal.at(i).toString());
        }
    }
    else
    {
        auto networks = DapListNetworksResponse(operationContext()).getListNetworks(Dap::jsonObjectToParamMap(p));
        for(const auto& n : networks)
            listNetworks.push_back(n);
    }

    for(const std::string& netName : listNetworks)
    {
        DapJsonObject netObj;
        Dap::ParamMap request = {
            {Dap::KeysParam::NETWORK_NAME, netName},
            {Dap::KeysParam::NODE_URL, currentNodeUrl}
        };
        auto result = DapNetworkStatusResponse().getNetworkStatus(request, &errorMsg);

        if(!errorMsg.empty())
            dapWarning() << "Error. There are problems in the output." << errorMsg;

        std::string qNetwork = result.network;
        std::string qCurrantState = result.currantState;
        std::string qTargetState = result.targetState;
        std::string qCurrentAddress = result.currentAddress;
        std::string qTotalLinks = result.totalLinks;
        std::string qActiveLinks = result.activeLinks;
        std::string qSyncPercent = result.syncPercent;

        netObj.insert("name", qNetwork.empty() ? netName : qNetwork);
        netObj.insert("networkState", qCurrantState);
        netObj.insert("targetState", qTargetState);
        netObj.insert("nodeAddress", qCurrentAddress);
        netObj.insert("errorMessage", errorMsg);
        netObj.insert("linksCount", qTotalLinks.empty() ? "0" : qTotalLinks);
        netObj.insert("activeLinksCount", qActiveLinks.empty() ? "0" : qActiveLinks);
        netObj.insert("displayNetworkState", convertState(qCurrantState));
        netObj.insert("displayTargetState", convertState(qTargetState));

        double percent = 0;
        if(!qSyncPercent.empty())
        {
            char* end = nullptr;
            percent = strtod(qSyncPercent.c_str(), &end);
        }
        percent *= 0.45f;
        netObj.insert("syncPercent", percent);
        netObj.insert("syncPercentRaw", qSyncPercent);

        netArr.append(DapJsonValue(netObj));
    }

    DapJsonObject resultObj;
    resultObj.insert(RESULT_KEY, DapJsonValue(netArr));

    return DapJsonValue(resultObj);
}

std::string DapGetNetworksStateCommand::convertState(const std::string& state)
{
    auto it = s_stateStrings.find(state);
    if(it != s_stateStrings.end())
    {
        return it->second;
    }

    const std::string substr = "NET_STATE_";
    if(state.find(substr) != std::string::npos)
    {
        std::string result = state;
        size_t pos = result.find(substr);
        if(pos == 0)
            result = result.substr(substr.size());
        return result;
    }

    return state;
}

REGISTER_COMMAND_READ(DapGetNetworksStateCommand, "network")
