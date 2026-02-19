#include "DapGetSrvDexPairsCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexPairsRequest.h"
#include "Requests/Response/DapListNetworksResponse.h"
#include "Helpers/DapRequestTypes.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetSrvDexPairsCommand"

DapGetSrvDexPairsCommand::DapGetSrvDexPairsCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetSrvDexPairsCommand::executeCommand(const DapJsonObject& params)
{
    std::string net = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string currentNodeUrl = nodeUrl();

    std::vector<std::string> netList;
    if(params.contains(Dap::KeysParam::NETWORK_LIST))
    {
        DapJsonValue listVal = params.value(Dap::KeysParam::NETWORK_LIST);
        if(listVal.isArray())
        {
            DapJsonArray arr = listVal.toArray();
            for(int i = 0; i < arr.size(); ++i)
            {
                std::string s = arr.at(i).toString();
                if(!s.empty())
                    netList.push_back(s);
            }
        }
    }

    if(!net.empty())
    {
        netList.push_back(net);
    }
    else if(netList.empty())
    {
        auto cppNetworks = DapListNetworksResponse(operationContext()).getListNetworks(Dap::jsonObjectToParamMap(params));
        for(const auto& n : cppNetworks)
            netList.push_back(n);
    }

    DapJsonObject obj;

    for(const std::string& network : netList)
    {
        Dap::ParamMap request = {
            {Dap::KeysParam::NETWORK_NAME, network},
            {Dap::KeysParam::NODE_URL, currentNodeUrl}
        };

        auto resultJson = DapSrvDexPairsRequest(operationContext()).requestToNode(request);
        auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetSrvDexPairsCommand get pairs");

        DapJsonValue result = resultStruct.result;

        if(result.isArray() && !result.toArray().isEmpty())
        {
            DapJsonValue firstElement = result.toArray().at(0);
            if(firstElement.isObject())
            {
                obj.insert(network, firstElement.toObject());
            }
        }
        else if(result.isObject())
        {
            obj.insert(network, result.toObject());
        }
        else
        {
            dapWarning() << "[DapGetSrvDexPairsCommand] Invalid response format";
            continue;
        }
    }

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, DapJsonValue(obj));

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetSrvDexPairsCommand, "exchange")
