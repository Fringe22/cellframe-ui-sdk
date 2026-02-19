#include "DapGetNodeVersionCommand.h"
#include "Response/DapVersionResponse.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetNodeVersionCommand"

DapGetNodeVersionCommand::DapGetNodeVersionCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetNodeVersionCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject p = params;
    p.insert(Dap::KeysParam::NODE_URL, nodeUrl());

    std::string nodeVersion = DapVersionResponse().getVersion(Dap::jsonObjectToParamMap(p));
    std::string errorMsg;

    if(nodeVersion.empty())
        errorMsg = "Error. Can't get version of node";

    DapJsonObject data;
    if(!errorMsg.empty())
    {
        data.insert(MESSAGE, errorMsg);
    }
    else
    {
        data.insert(LAST_VERSION, nodeVersion);
    }

    DapJsonObject resultObj;
    if(!errorMsg.empty())
        resultObj.insert(ERROR_KEY, errorMsg);
    resultObj.insert(RESULT_KEY, DapJsonValue(data));

    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapGetNodeVersionCommand, "node")
