#include "DapVersionResponse.h"
#include "DapRequestTypes.h"
#include "DapRequestBase.h"
#include <DapLogCpp/DapLog.h>

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>

#include <sstream>
#include <algorithm>

#define LOG_TAG "DapVersionResponse"

static std::string trim(const std::string& s)
{
    auto start = s.find_first_not_of(" \t");
    if(start == std::string::npos) return "";
    auto end = s.find_last_not_of(" \t");
    return s.substr(start, end - start + 1);
}

static std::string lastWord(const std::string& s)
{
    std::istringstream iss(s);
    std::string word;
    while(iss >> word) {}
    return word;
}

std::string DapVersionResponse::getVersion(const Dap::ParamMap& a_params)
{
    auto resultJson = requestToNode(a_params);
    auto resultStruct = getJsonResultDoc(resultJson, "getVersion");

    if(resultStruct.result.isNull())
    {
        dapWarning() << "[getVersion] The result block is empty, possibly an error.";
        return "";
    }
    if(!resultStruct.result.isArray())
    {
        dapWarning() << "[getVersion] the output is not a list.";
        return "";
    }
    DapJsonArray arr = resultStruct.result.toArray();
    if(arr.isEmpty())
    {
        dapWarning() << "[getVersion] array is empty.";
        return "";
    }
    DapJsonValue firstElem = arr.at(0);
    if(!firstElem.isObject())
        return "";

    DapJsonObject obj = firstElem.toObject();
    std::string status = trim(obj.value("status").toString());
    if(!status.empty())
        return lastWord(status);

    return "";
}
