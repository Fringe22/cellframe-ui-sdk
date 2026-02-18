#include "DapXchangeAverageResponse.h"
#include "DapRequestTypes.h"
#include "DapRequestBase.h"

#include <DapLogCpp/DapLog.h>
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>

#include <ctime>
#include <cstring>
#include <cstdlib>

#define LOG_TAG "DapXchangeAverageResponse"

static int64_t rfc2822ToSeconds(const char* dateStr)
{
    if(!dateStr || !dateStr[0])
        return 0;

    struct tm tm = {};
    int tzOffset = 0;

#if defined(__APPLE__) || defined(__FreeBSD__)
    const char* rest = strptime(dateStr, "%a, %d %b %Y %H:%M:%S", &tm);
#else
    const char* rest = strptime(dateStr, "%a, %d %b %Y %H:%M:%S", &tm);
#endif
    if(!rest)
        return 0;

    while(*rest == ' ') ++rest;
    if(*rest == '+' || *rest == '-')
    {
        int sign = (*rest == '-') ? -1 : 1;
        ++rest;
        if(rest[0] && rest[1] && rest[2] && rest[3])
        {
            int h = ((rest[0]-'0')*10 + (rest[1]-'0')) * 60;
            int m = (rest[2]-'0')*10 + (rest[3]-'0');
            tzOffset = sign * (h + m);
        }
    }

    time_t t = timegm(&tm);
    t -= tzOffset * 60;
    return static_cast<int64_t>(t);
}

std::pair<int64_t, std::string> DapXchangeAverageResponse::getXchangeAverage(const Dap::ParamMap& a_params)
{
    auto nodeAverage = DapXchangeAverageRequest::requestToNode(a_params);
    auto resultStruct = getJsonResultDoc(nodeAverage, "getXchangeAverage current rate");

    std::pair<int64_t, std::string> resultPair{0, "0.0"};

    if(resultStruct.result.isNull())
        return resultPair;

    if(!resultStruct.result.isArray())
        return resultPair;

    DapJsonArray arr = resultStruct.result.toArray();
    if(arr.isEmpty())
        return resultPair;

    DapJsonValue firstElem = arr.at(0);
    if(!firstElem.isObject())
        return resultPair;

    DapJsonObject obj = firstElem.toObject();

    if(obj.contains("errors"))
        return resultPair;

    if(!obj.contains("last_rate") || !obj.contains("last_rate_time"))
    {
        dapWarning() << "[getXchangeAverage] Either the structure or the names of the keys have changed.";
        return resultPair;
    }

    std::string rateStr = obj.value("last_rate").toString();
    std::string timeStr = obj.value("last_rate_time").toString();
    if(!rateStr.empty())
        resultPair.second = rateStr;
    if(!timeStr.empty())
        resultPair.first = rfc2822ToSeconds(timeStr.c_str());

    return resultPair;
}
