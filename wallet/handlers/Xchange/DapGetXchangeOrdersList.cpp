#include "DapGetXchangeOrdersList.h"
#include "Helpers/DapRequestTypes.h"
#include "Requests/RequestValidator/Xchange/DapXchangeOrdersRequest.h"
#include "Requests/Response/DapListNetworksResponse.h"
#include "Requests/DapRequestBase.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetXchangeOrdersList"

DapGetXchangeOrdersList::DapGetXchangeOrdersList(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetXchangeOrdersList::executeCommand(const DapJsonObject& params)
{
    std::string net = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string currentNodeUrl = nodeUrl();
    std::string ownerAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string status = params.value("status").toString();

    std::vector<std::string> netList;
    if(params.contains(Dap::KeysParam::NETWORK_LIST))
    {
        DapJsonArray netArr = params.value(Dap::KeysParam::NETWORK_LIST).toArray();
        for(int i = 0; i < netArr.size(); ++i)
        {
            netList.push_back(netArr.at(i).toString());
        }
    }
    if(!net.empty())
    {
        netList.push_back(net);
    }
    else if(netList.empty())
    {
        DapJsonObject netParamsObj = params;
        netParamsObj.insert(Dap::KeysParam::NODE_URL, DapJsonValue(currentNodeUrl));
        auto networks = DapListNetworksResponse().getListNetworks(Dap::jsonObjectToParamMap(netParamsObj));
        for(const auto& n : networks)
        {
            netList.push_back(n);
        }
    }

    DapJsonObject obj;

    for(const auto& networkName : netList)
    {
        Dap::ParamMap request = {
            {Dap::KeysParam::NETWORK_NAME, networkName},
            {Dap::KeysParam::NODE_URL, currentNodeUrl}
        };
        auto resultJson = DapXchangeOrdersRequest(operationContext()).requestToNode(request);
        auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetXchangeOrdersList get orders");

        DapJsonValue resultValue = resultStruct.result;
        if(!resultValue.isArray())
        {
            dapWarning() << "[" LOG_TAG "] Unknown problem";
            continue;
        }
        DapJsonArray resaltArray = resultValue.toArray();
        if(resaltArray.isEmpty())
        {
            dapWarning() << "[" LOG_TAG "] resaltArray.isEmpty()";
            continue;
        }

        DapJsonObject firstObject = resaltArray.at(0).toObject();

        DapJsonArray ordersArray;
        if(firstObject.contains("orders"))
        {
            ordersArray = firstObject.value("orders").toArray();
        }
        else if(firstObject.contains("ORDERS"))
        {
            ordersArray = firstObject.value("ORDERS").toArray();
        }
        else
        {
            dapWarning() << "[" LOG_TAG "] !firstObject.contains(orders/ORDERS)";
            continue;
        }

        DapJsonArray arrOrders;
        for(int i = 0; i < ordersArray.size(); ++i)
        {
            DapJsonObject item = ordersArray.at(i).toObject();

            bool isNewFormat = item.contains("sell_token") && item.contains("buy_token");
            bool isOldFormat = item.contains("token_sell") && item.contains("token_buy");

            if(!isNewFormat && !isOldFormat)
            {
                dapWarning() << "[" LOG_TAG "] Unknown order format - missing token fields";
                continue;
            }

            if(!item.contains("order_hash") || !item.contains("rate"))
            {
                dapWarning() << "[" LOG_TAG "] Missing required fields (order_hash, rate)";
                continue;
            }

            DapJsonObject orderObject;
            orderObject.insert("order_hash", item.value("order_hash"));
            orderObject.insert("order_root", item.value("order_root"));
            orderObject.insert("rate", DapJsonValue(item.value("rate").toString()));
            orderObject.insert("network", DapJsonValue(networkName));

            if(isNewFormat)
            {
                orderObject.insert("sell_token", item.value("sell_token"));
                orderObject.insert("buy_token", item.value("buy_token"));
                orderObject.insert("amount", item.value("remain_coins"));
                orderObject.insert("amount_datoshi", item.value("remain_datoshi"));
                orderObject.insert("owner_addr", item.value("seller_addr"));
                orderObject.insert("availability", item.value("availability"));
                orderObject.insert("pair", item.value("pair"));
                orderObject.insert("proposed_amount", item.value("remain_coins"));
                orderObject.insert("filled", DapJsonValue(std::string("0")));
            }
            else
            {
                orderObject.insert("sell_token", item.value("token_sell"));
                orderObject.insert("buy_token", item.value("token_buy"));
                orderObject.insert("amount", item.value("amount_coins"));
                orderObject.insert("amount_datoshi", item.value("amount_datoshi"));
                orderObject.insert("owner_addr", item.value("owner_addr"));
                orderObject.insert("availability", item.value("status"));
                orderObject.insert("proposed_amount", item.value("proposed_coins"));
                orderObject.insert("filled", DapJsonValue(std::to_string(item.value("filled_percent").toInt())));
            }

            arrOrders.append(DapJsonValue(orderObject));
        }
        obj.insert(networkName, DapJsonValue(arrOrders));
    }

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, DapJsonValue(obj));
    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetXchangeOrdersList, "exchange")
