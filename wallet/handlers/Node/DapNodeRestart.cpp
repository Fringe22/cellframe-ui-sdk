#include "DapNodeRestart.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/DapExitRequest.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapNodeRestart"

DapNodeRestart::DapNodeRestart(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapNodeRestart::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap p = Dap::jsonObjectToParamMap(params);
    p[Dap::KeysParam::NODE_URL] = nodeUrl();

    DapExitRequest(operationContext()).requestToNode(p);

    DapJsonObject resultObj;
    resultObj.insert(RESULT_KEY, DapJsonValue(std::string("")));
    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapNodeRestart, "node")
