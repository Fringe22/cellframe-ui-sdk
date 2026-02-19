#include "DapAddNodeCommand.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Node/DapNodeAddRequest.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapAddNodeCommand"

DapAddNodeCommand::DapAddNodeCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapAddNodeCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject p = params;
    p.insert(Dap::KeysParam::NODE_URL, nodeUrl());

    auto jsonResult = DapNodeAddRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(p));
    std::string result;
    if(!jsonResult.rawString().empty())
    {
        DapJsonDocument doc = DapJsonDocument::fromJson(jsonResult.rawString());
        if(!doc.isNull() && doc.isObject())
        {
            DapJsonValue resultVal = doc.object().value("result");
            result = resultVal.toString();
        }
    }

    dapDebug() << "[DapAddNodeCommand] result:" << result;

    DapJsonObject resultObj;
    if(!result.empty())
    {
        if(result.find("Successfully added") != std::string::npos)
        {
            resultObj.insert(RESULT_KEY, std::string("successfully"));
        }
        else
        {
            resultObj.insert(ERROR_KEY, result);
        }
    }
    else
    {
        resultObj.insert(ERROR_KEY, std::string("Node is offline"));
    }

    return DapJsonValue(resultObj);
}

void DapAddNodeCommand::forceStopAllOperations()
{
    dapDebug() << "[DapAddNodeCommand] Force stopping all operations due to shutdown";
    DapAbstractCommand::forceStopAllOperations();
}

REGISTER_COMMAND_READ(DapAddNodeCommand, "node")
