#include "DapNodeDumpCommand.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Node/DapNodeDumpRequest.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapNodeDumpCommand"

DapNodeDumpCommand::DapNodeDumpCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapNodeDumpCommand::executeCommand(const DapJsonObject& params)
{
    if(isShuttingDown())
    {
        dapWarning() << "[" << name() << "] Aborting executeCommand - application is shutting down";
        DapJsonObject errorObj;
        errorObj.insert(ERROR_KEY, std::string("Node dump operation aborted - application shutting down"));
        return DapJsonValue(errorObj);
    }

    DapJsonObject p = params;
    p.insert(Dap::KeysParam::NODE_URL, nodeUrl());

    auto jsonResult = DapNodeDumpRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(p));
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

    DapJsonObject resultObj;
    if(result.find("node_addr") != std::string::npos)
    {
        resultObj.insert(RESULT_KEY, result);
    }
    else
    {
        resultObj.insert(ERROR_KEY, result);
    }

    return DapJsonValue(resultObj);
}

void DapNodeDumpCommand::forceStopAllOperations()
{
    dapDebug() << "[" << name() << "] forceStopAllOperations() called - stopping node dump operation";
    m_shuttingDown = true;
}

REGISTER_COMMAND_READ(DapNodeDumpCommand, "node")
