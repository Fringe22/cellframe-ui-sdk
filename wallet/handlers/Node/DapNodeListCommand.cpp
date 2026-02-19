#include "DapNodeListCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/Node/DapNodeListRequest.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <regex>

#define LOG_TAG "DapNodeListCommand"

DapNodeListCommand::DapNodeListCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapNodeListCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap paramMap = Dap::jsonObjectToParamMap(params);

    std::string result = DapNodeListRequest(operationContext()).requestToNodeText(paramMap);

    DapJsonObject resultObj;

    std::regex regular(
        R"(([0-9A-Fa-f]{1,4}(::[0-9A-Fa-f]{1,4}){3})(\s+)(\b((?:\d{1,3}\.){3}\d{1,3})\b)(\s+)(\d{2,5})(\s+)(\w{3},\s\d{2}\s\w{3}\s\d{4}\s\d{2}:\d{2}:\d{2}\s[+-]\d{4}))");

    auto matchBegin = std::sregex_iterator(result.begin(), result.end(), regular);
    auto matchEnd = std::sregex_iterator();

    if(matchBegin != matchEnd)
    {
        DapJsonArray arr;

        for(auto it = matchBegin; it != matchEnd; ++it)
        {
            std::smatch match = *it;
            DapJsonObject obj;

            obj.insert("node address", DapJsonValue(match[1].str()));
            obj.insert("ipv4", DapJsonValue(match[4].str()));
            obj.insert("port", DapJsonValue(match[7].str()));
            obj.insert("date", DapJsonValue(match[9].str()));

            arr.append(DapJsonValue(obj));
        }

        resultObj.insert(RESULT_KEY, DapJsonValue(arr));
    }
    else
    {
        resultObj.insert(ERROR_KEY, DapJsonValue(result));
    }

    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapNodeListCommand, "node")
