#include "DapGetXchangeTokenPair.h"
#include "Helpers/DapRequestTypes.h"
#include "RequestValidator/Xchange/DapXchangeTokenPairListRequest.h"
#include "Response/DapListNetworksResponse.h"
#include "Requests/DapRequestBase.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetXchangeTokenPair"

DapGetXchangeTokenPair::DapGetXchangeTokenPair(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetXchangeTokenPair::executeCommand(const DapJsonObject& params)
{
    std::string currentNodeUrl = nodeUrl();
    std::string net = params.value(Dap::KeysParam::NETWORK_NAME).toString();

    std::vector<std::string> netList;
    if(!net.empty())
    {
        netList.push_back(net);
    }
    else if(params.contains(Dap::KeysParam::NETWORK_LIST))
    {
        DapJsonArray netArr = params.value(Dap::KeysParam::NETWORK_LIST).toArray();
        for(int i = 0; i < netArr.size(); ++i)
        {
            netList.push_back(netArr.at(i).toString());
        }
    }
    else
    {
        DapJsonObject netParamsObj = params;
        netParamsObj.insert(Dap::KeysParam::NODE_URL, DapJsonValue(currentNodeUrl));
        auto networks = DapListNetworksResponse().getListNetworks(Dap::jsonObjectToParamMap(netParamsObj));
        for(const auto& n : networks)
        {
            netList.push_back(n);
        }
    }

    DapJsonArray arrPairs;

    for(const auto& networkName : netList)
    {
        Dap::ParamMap request = {
            {Dap::KeysParam::NETWORK_NAME, networkName},
            {Dap::KeysParam::NODE_URL, currentNodeUrl}
        };
        auto resultJson = DapXchangeTokenPairListRequest(operationContext()).requestToNode(request);
        auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetXchangeTokenPair get pair list");

        DapJsonValue resultValue = resultStruct.result;
        if(resultValue.isNull() || !resultValue.isArray())
        {
            dapWarning() << "[" LOG_TAG "] Result is null";
            continue;
        }

        DapJsonArray level1 = resultValue.toArray();
        if(level1.isEmpty())
        {
            continue;
        }

        DapJsonObject pairObject = level1.at(0).toObject();
        if(pairObject.isEmpty())
        {
            continue;
        }

        if(!pairObject.contains("tickers_pair"))
        {
            continue;
        }

        DapJsonArray pairArray = pairObject.value("tickers_pair").toArray();

        for(int i = 0; i < pairArray.size(); ++i)
        {
            DapJsonObject item = pairArray.at(i).toObject();
            if(item.size() != 2)
            {
                continue;
            }
            if(!item.contains("ticker_1") || !item.contains("ticker_2"))
            {
                dapWarning() << "[" LOG_TAG "] The keys for the tokens have been changed.";
                continue;
            }

            std::string token_1 = item.value("ticker_1").toString();
            std::string token_2 = item.value("ticker_2").toString();

            DapJsonObject pair;
            pair.insert(Dap::KeysParam::TOKEN_FROM, DapJsonValue(token_1));
            pair.insert(Dap::KeysParam::TOKEN_TO, DapJsonValue(token_2));
            pair.insert(Dap::KeysParam::NETWORK_NAME, DapJsonValue(networkName));
            arrPairs.append(DapJsonValue(pair));
        }
    }

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, DapJsonValue(arrPairs));
    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetXchangeTokenPair, "exchange")
