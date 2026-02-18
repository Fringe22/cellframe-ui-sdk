#include "DapGetListOrdersResponse.h"
#include "DapRequestTypes.h"
#include "DapRequestBase.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>
#include <DapLogCpp/DapLog.h>

#include <ctime>
#include <cstdio>
#include <cstring>

#define LOG_TAG "DapGetListOrdersResponse"

static std::string formatRfc2822ToLocal(const char* dateStr)
{
    if(!dateStr || !dateStr[0])
        return dateStr ? dateStr : "";

    struct tm tm = {};
    int tzOffset = 0;
    const char* rest = nullptr;

    rest = strptime(dateStr, "%a, %d %b %Y %H:%M:%S", &tm);
    if(!rest)
        return dateStr;

    while(*rest == ' ') ++rest;
    if(*rest == '+' || *rest == '-')
    {
        int sign = (*rest == '-') ? -1 : 1;
        ++rest;
        tzOffset = 0;
        if(rest[0] && rest[1] && rest[2] && rest[3])
        {
            int h = ((rest[0]-'0')*10 + (rest[1]-'0')) * 60;
            int m = (rest[2]-'0')*10 + (rest[3]-'0');
            tzOffset = sign * (h + m);
        }
    }

    time_t t = timegm(&tm);
    t -= tzOffset * 60;
    struct tm* localTm = localtime(&t);
    if(!localTm)
        return dateStr;

    char buf[32];
    snprintf(buf, sizeof(buf), "%04d-%02d-%02d %02d:%02d:%02d",
             localTm->tm_year + 1900, localTm->tm_mon + 1, localTm->tm_mday,
             localTm->tm_hour, localTm->tm_min, localTm->tm_sec);
    return buf;
}

static const char* s_order_string_fields[] = {
    "node_addr", "node_location", "pkey", "price_token",
    "price_unit", "direction", "srv_uid", NULL
};

static const char* s_order_int_fields[] = {
    "version", "ext_size", "timestamp", NULL
};

static const char* s_order_large_int_fields[] = {
    "price_datoshi", "units", "price_coins", NULL
};

static void extractOrderItem(const DapJsonObject& item, std::map<std::string, std::string>& resultItem)
{
    std::string hashVal = item.value("order").toString();
    std::string nodeAddr = item.value("node_addr").toString();
    if(hashVal.empty() || nodeAddr.empty())
        return;

    resultItem["hash"] = hashVal;
    resultItem["node_addr"] = nodeAddr;

    std::string created = item.value("created").toString();
    if(!created.empty())
        resultItem["created"] = formatRfc2822ToLocal(created.c_str());

    for(int i = 0; s_order_string_fields[i]; ++i)
    {
        if(strcmp(s_order_string_fields[i], "node_addr") == 0)
            continue;
        std::string val = item.value(s_order_string_fields[i]).toString();
        if(!val.empty())
            resultItem[s_order_string_fields[i]] = val;
    }

    for(int i = 0; s_order_int_fields[i]; ++i)
    {
        if(item.contains(s_order_int_fields[i]))
            resultItem[s_order_int_fields[i]] = std::to_string(item.value(s_order_int_fields[i]).toInt64());
    }

    for(int i = 0; s_order_large_int_fields[i]; ++i)
    {
        std::string val = item.value(s_order_large_int_fields[i]).toString();
        if(!val.empty())
            resultItem[s_order_large_int_fields[i]] = val;
    }
}

OrdersListResult DapGetListOrdersResponse::getOrdersList(const Dap::ParamMap& a_params)
{
    OrdersListResult result;

    auto respondVar = DapNetSrvFindOrderRequest::requestToNode(a_params);
    auto respond = getJsonResultDoc(respondVar, "net_srv order find");

    if(respond.result.isNull() && respond.error.empty())
    {
        dapWarning() << "[DapGetListOrdersResponse] Empty response - node may not be available";
        result.error = "Node may not be available";
        result.isNodeError = true;
        return result;
    }

    if(!respond.error.empty())
    {
        dapWarning() << "[DapGetListOrdersResponse] Get orders list. Error:" << respond.error;
        result.error = respond.error;
        return result;
    }

    if(!respond.result.isArray())
    {
        dapWarning() << "[DapGetListOrdersResponse] Result is not array";
        return result;
    }

    DapJsonArray resArr = respond.result.toArray();
    if(resArr.isEmpty())
    {
        dapWarning() << "[DapGetListOrdersResponse] Result array is empty";
        return result;
    }

    DapJsonValue firstVal = resArr.at(0);
    if(!firstVal.isObject())
        return result;

    DapJsonObject ordersObject = firstVal.toObject();

    DapJsonValue errorsVal = ordersObject.value("errors");
    if(errorsVal.isArray())
    {
        DapJsonArray errorsArr = errorsVal.toArray();
        if(errorsArr.size() > 0)
        {
            DapJsonValue firstErr = errorsArr.at(0);
            if(firstErr.isObject())
            {
                DapJsonObject errObj = firstErr.toObject();
                int code = errObj.value("code").toInt();
                std::string msgStr = errObj.value("message").toString();
                if(msgStr.empty())
                    msgStr = std::to_string(errObj.value("message").toInt());

                char buf[256];
                snprintf(buf, sizeof(buf), "Code: %d, Message: %s", code, msgStr.c_str());
                result.error = buf;
                dapWarning() << "[DapGetListOrdersResponse]" << buf;
                return result;
            }
        }
    }

    DapJsonValue ordersVal = ordersObject.value("orders");
    if(!ordersVal.isArray())
    {
        dapWarning() << "[DapGetListOrdersResponse] orders field not found";
        return result;
    }

    DapJsonArray orders = ordersVal.toArray();
    for(int i = 0; i < orders.size(); ++i)
    {
        DapJsonValue itemVal = orders.at(i);
        if(!itemVal.isObject())
            continue;

        DapJsonObject item = itemVal.toObject();
        std::map<std::string, std::string> resultItem;
        extractOrderItem(item, resultItem);
        if(!resultItem.empty())
            result.orders.push_back(std::move(resultItem));
    }
    return result;
}
