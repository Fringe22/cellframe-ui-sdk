#include "DapGetListOrdersCommand.h"
#include "RequestValidator/NetSrv/DapNetSrvFindOrderRequest.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include "Requests/DapRequestBase.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <regex>
#include <sstream>
#include <iomanip>
#include <ctime>

#define LOG_TAG "DapGetListOrdersCommand"

namespace
{
// Parse RFC2822 date string to "yyyy-MM-dd HH:mm:ss" format
std::string formatRfc2822Date(const std::string& dateStr)
{
    if(dateStr.empty())
        return dateStr;
    std::tm tm = {};
    std::istringstream ss(dateStr);
    ss >> std::get_time(&tm, "%a, %d %b %Y %H:%M:%S");
    if(ss.fail())
        return dateStr;
    std::ostringstream out;
    out << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return out.str();
}
}

DapGetListOrdersCommand::DapGetListOrdersCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetListOrdersCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap paramsMap = Dap::jsonObjectToParamMap(params);
    DapJsonObject objOrders;
    std::string errMsg;

    std::vector<std::string> listNetworks;
    if(params.contains(Dap::KeysParam::NETWORK_NAME))
    {
        listNetworks.push_back(params.value(Dap::KeysParam::NETWORK_NAME).toString());
    }
    else if(params.contains(Dap::KeysParam::NETWORK_LIST))
    {
        DapJsonArray netArr = params.value(Dap::KeysParam::NETWORK_LIST).toArray();
        for(int i = 0; i < netArr.size(); ++i)
        {
            listNetworks.push_back(netArr.at(i).toString());
        }
    }

    for(const std::string& net : listNetworks)
    {
        DapJsonArray arrOrders;
        Dap::ParamMap requestMap = paramsMap;
        requestMap[Dap::KeysParam::NETWORK_NAME] = net;

        auto resultJson = DapNetSrvFindOrderRequest(operationContext()).requestToNode(requestMap);
        auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetListOrdersCommand");

        DapJsonValue resultVal = resultStruct.result;
        if(resultVal.isNull())
        {
            dapWarning() << "[" LOG_TAG "] Result is null";
            continue;
        }
        if(!resultVal.isArray())
        {
            continue;
        }
        DapJsonArray level1 = resultVal.toArray();
        if(level1.isEmpty())
        {
            continue;
        }
        DapJsonObject ordersObject = level1.at(0).toObject();
        if(ordersObject.contains("errors"))
        {
            DapJsonArray errorsList = ordersObject.value("errors").toArray();
            if(!errorsList.isEmpty())
            {
                DapJsonObject firstObject = errorsList.at(0).toObject();
                int code = firstObject.value("code").toInt();
                std::string message = firstObject.value("message").toString();
                errMsg = "Code: " + std::to_string(code) + " Message: " + message;
            }
        }
        if(!ordersObject.contains("orders"))
        {
            dapWarning() << "[" LOG_TAG "] orders not found.";
            continue;
        }
        DapJsonArray orders = ordersObject.value("orders").toArray();

        for(int i = 0; i < orders.size(); ++i)
        {
            DapJsonObject item = orders.at(i).toObject();
            if(!item.contains("order") || !item.contains("node_addr"))
            {
                continue;
            }

            DapJsonObject resultItem;
            std::string hash = item.value("order").toString();
            resultItem.insert("hash", hash);

            for(const std::string& key : item.keys())
            {
                if(key == "hash")
                {
                    continue;
                }
                if(key == "created")
                {
                    std::string dateStr = item.value(key).toString();
                    resultItem.insert("created", formatRfc2822Date(dateStr));
                    continue;
                }
                if(key == "srv_uid")
                {
                    std::string value = item.value(key).toString();
                    value = (value == uids.vpn) ? "VPN" :
                           (value == uids.stake) ? "Stake" : "Other";
                    resultItem.insert(key, value);
                    continue;
                }
                DapJsonValue value = item.value(key);
                if(value.isString())
                {
                    resultItem.insert(key, value.toString());
                }
                else
                {
                    resultItem.insert(key, std::to_string(value.toInt()));
                }
            }

            arrOrders.append(DapJsonValue(resultItem));
        }
        objOrders.insert(net, DapJsonValue(arrOrders));
    }

    if(!errMsg.empty())
    {
        dapWarning() << "[" LOG_TAG "]" << errMsg;
    }

    DapJsonObject resultObj;
    resultObj.insert(RESULT_KEY, objOrders);
    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapGetListOrdersCommand, "network")
