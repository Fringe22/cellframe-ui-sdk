#include "DapRemoveChainsOrGdbCommand.h"
#include "RequestValidator/Remove/DapRemoveChainsRequest.h"
#include "RequestValidator/Remove/DapRemoveGDBRequest.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>

#define LOG_TAG "DapRemoveChainsOrGdbCommand"

DapRemoveChainsOrGdbCommand::DapRemoveChainsOrGdbCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapRemoveChainsOrGdbCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap paramsMap = Dap::jsonObjectToParamMap(params);
    std::string flag;
    auto it = paramsMap.find(Dap::KeysParam::FLAG);
    if(it != paramsMap.end())
    {
        flag = it->second;
    }

    std::string result;
    if(flag == "chains")
    {
        auto chainResult = DapRemoveChainsRequest(operationContext()).requestToNode(paramsMap);
        result = DapJsonDocument::fromJson(chainResult.rawString()).toJson();
    }
    else if(flag == "gdb")
    {
        auto gdbResult = DapRemoveGDBRequest(operationContext()).requestToNode(paramsMap);
        result = DapJsonDocument::fromJson(gdbResult.rawString()).toJson();
    }
    else
    {
        auto gdbResult = DapRemoveGDBRequest(operationContext()).requestToNode(paramsMap);
        result = DapJsonDocument::fromJson(gdbResult.rawString()).toJson();

        auto chainResult = DapRemoveChainsRequest(operationContext()).requestToNode(paramsMap);
        result += DapJsonDocument::fromJson(chainResult.rawString()).toJson();
    }

    DapJsonObject resultObj;
    resultObj.insert(RESULT_KEY, result);
    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapRemoveChainsOrGdbCommand, "general")
