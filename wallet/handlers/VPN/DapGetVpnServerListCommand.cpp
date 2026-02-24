#include "DapGetVpnServerListCommand.h"
#include "Response/DapGetListOrdersResponse.h"
#include "Response/DapGetNodeIPResponse.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <algorithm>
#include <cctype>

#define LOG_TAG "DapGetVpnServerListCommand"

DapGetVpnServerListCommand::DapGetVpnServerListCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetVpnServerListCommand::executeCommand(const DapJsonObject& params)
{
    DapAbstractCommand::executeCommand(params);
    Dap::ParamMap paramsMap = Dap::jsonObjectToParamMap(params);
    paramsMap[Dap::KeysParam::SRV_UID] = "1";

    DapJsonObject resultObj;
    std::string errMsg;
    std::string nodeErrorMsg;

    OrdersListResult ordersResult = DapGetListOrdersResponse(operationContext()).getOrdersList(paramsMap);

    DapJsonArray orders;
    for(const auto& orderMap : ordersResult.orders)
    {
        DapJsonObject obj;
        for(const auto& [k, v] : orderMap)
        {
            obj.insert(k, v);
        }
        orders.append(obj);
    }

    if(ordersResult.isNodeError)
    {
        nodeErrorMsg = ordersResult.error;
        dapWarning() << "[" LOG_TAG "] Node error:" << nodeErrorMsg;
    }

    // Empty orders list is not an error - there may simply be no orders available
    if(orders.isEmpty())
    {
        dapDebug() << "[" LOG_TAG "] No orders found";
        if(!nodeErrorMsg.empty())
        {
            resultObj.insert(ERROR_KEY, nodeErrorMsg);
        }
        resultObj.insert(RESULT_KEY, DapJsonArray());
        return DapJsonValue(resultObj);
    }

    dapDebug() << "[" LOG_TAG "] Received" << orders.size() << "orders";

    std::vector<std::string> nodeAddresses;
    for(int i = 0; i < orders.size(); ++i)
    {
        DapJsonObject order = orders.at(i).toObject();
        std::string nodeAddr = order.value("node_addr").toString();
        if(!nodeAddr.empty())
        {
            auto it = std::find(nodeAddresses.begin(), nodeAddresses.end(), nodeAddr);
            if(it == nodeAddresses.end())
            {
                nodeAddresses.push_back(nodeAddr);
            }
        }
    }

    if(nodeAddresses.empty())
    {
        errMsg = "No node addresses found in orders";
        resultObj.insert(ERROR_KEY, errMsg);
        return DapJsonValue(resultObj);
    }

    dapDebug() << "[" LOG_TAG "] Requesting IPs for" << nodeAddresses.size() << "node addresses";

    auto cppNodeIpMap = DapGetNodeIPResponse().getNodeIPs(paramsMap);
    std::map<std::string, std::pair<std::string, int>> nodeIpMap;
    for(const auto& [k, v] : cppNodeIpMap)
    {
        dapDebug() << "[" LOG_TAG "] NodeIP entry:" << k << "->" << v.first << ":" << v.second;
        nodeIpMap[k] = v;
    }

    if(nodeIpMap.empty())
    {
        errMsg = "Failed to get node IP addresses";
        resultObj.insert(ERROR_KEY, errMsg);
        return DapJsonValue(resultObj);
    }

    dapDebug() << "[" LOG_TAG "] Received IP mapping for" << nodeIpMap.size() << "nodes";

    struct ServerData
    {
        std::string address;
        int port;
        std::string nodeAddr;
        std::string pkey;
        DapJsonArray prices;
    };

    std::map<std::string, ServerData> serversByNodeAddr;
    int skippedCount = 0;

    for(int i = 0; i < orders.size(); ++i)
    {
        DapJsonObject order = orders.at(i).toObject();
        std::string nodeAddr = order.value("node_addr").toString();

        auto ipIt = nodeIpMap.find(nodeAddr);
        if(ipIt == nodeIpMap.end())
        {
            skippedCount++;
            dapDebug() << "[" LOG_TAG "] Skipping node without IP mapping:" << nodeAddr;
            continue;
        }

        std::string ip = ipIt->second.first;
        int portVal = ipIt->second.second;

        std::string ipLower = ip;
        std::transform(ipLower.begin(), ipLower.end(), ipLower.begin(), [](unsigned char c) { return std::tolower(c); });
        if(ip.empty() || ipLower == "unknown ip")
        {
            skippedCount++;
            dapDebug() << "[" LOG_TAG "] Skipping node with unknown IP:" << nodeAddr;
            continue;
        }

        DapJsonObject priceObj;
        priceObj.insert("orderHash", order.value("hash").toString());
        priceObj.insert("priceToken", order.value("price_token").toString());
        priceObj.insert("priceDatoshi", order.value("price_datoshi").toString());
        priceObj.insert("price_coins", order.value("price_coins").toString());
        priceObj.insert("priceUnit", order.value("price_unit").toString());
        priceObj.insert("units", order.value("units").toString());
        priceObj.insert("created", order.value("created").toString());
        priceObj.insert("timestamp", order.value("timestamp").toString());
        priceObj.insert("version", order.value("version").toString());
        priceObj.insert("direction", order.value("direction").toString());
        priceObj.insert("srvUid", order.value("srv_uid").toString());

        auto serverIt = serversByNodeAddr.find(nodeAddr);
        if(serverIt != serversByNodeAddr.end())
        {
            serverIt->second.prices.append(DapJsonValue(priceObj));
            dapDebug() << "[" LOG_TAG "] Added additional price to node:" << nodeAddr
                << "total prices:" << serverIt->second.prices.size();
        }
        else
        {
            ServerData server;
            server.address = ip;
            server.port = portVal;
            server.nodeAddr = nodeAddr;
            server.pkey = order.value("pkey").toString();
            server.prices.append(DapJsonValue(priceObj));
            serversByNodeAddr[nodeAddr] = server;
        }
    }

    dapInfo() << "[" LOG_TAG "] Grouped" << serversByNodeAddr.size()
        << "unique servers, skipped" << skippedCount << "orders without IPs";

    if(serversByNodeAddr.empty())
    {
        errMsg = "No servers received IP addresses";
        resultObj.insert(ERROR_KEY, errMsg);
        return DapJsonValue(resultObj);
    }

    DapJsonArray serversArray;
    for(const auto& [key, server] : serversByNodeAddr)
    {
        (void)key;
        DapJsonObject serverObj;
        serverObj.insert("address", server.address);
        serverObj.insert("port", server.port);
        serverObj.insert("nodeAddr", server.nodeAddr);
        serverObj.insert("pkey", server.pkey);
        serverObj.insert("prices", server.prices);
        serversArray.append(DapJsonValue(serverObj));
    }

    dapInfo() << "[" LOG_TAG "] Successfully loaded" << serversArray.size() << "servers";

    if(!nodeErrorMsg.empty())
    {
        resultObj.insert(ERROR_KEY, nodeErrorMsg);
    }
    resultObj.insert(RESULT_KEY, serversArray);
    return DapJsonValue(resultObj);
}
