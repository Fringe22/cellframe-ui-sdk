#include "DapGetServiceLimitsCommand.h"
#include "RequestValidator/NetSrv/DapNetSrvGetLimitsRequest.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <regex>

#define LOG_TAG "DapGetServiceLimitsCommand"

DapGetServiceLimitsCommand::DapGetServiceLimitsCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetServiceLimitsCommand::executeCommand(const DapJsonObject& params)
{
    auto respond = DapNetSrvGetLimitsRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
    std::string result = respond.rawString();

    DapJsonObject resultObj;
    DapJsonObject data;

    bool isBadData = false;

    std::regex regularSEC(R"(SEC: (\S+))");
    std::smatch matchSEC;
    if(std::regex_search(result, matchSEC, regularSEC))
    {
        data.insert("SEC", matchSEC.str(1));
    }
    else
    {
        isBadData = true;
    }

    std::regex regularBYTES(R"(BYTES: (\S+))");
    std::smatch matchBYTES;
    if(std::regex_search(result, matchBYTES, regularBYTES))
    {
        data.insert("BYTES", matchBYTES.str(1));
    }
    else
    {
        isBadData = true;
    }

    if(isBadData)
    {
        resultObj.insert(ERROR_KEY, result);
    }
    else
    {
        resultObj.insert(RESULT_KEY, data);
    }

    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapGetServiceLimitsCommand, "network")
