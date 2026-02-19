#include "DapGetSrvDexStatusCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexStatusRequest.h"
#include "Helpers/DapRequestTypes.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetSrvDexStatusCommand"

DapGetSrvDexStatusCommand::DapGetSrvDexStatusCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetSrvDexStatusCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap requestMap = Dap::jsonObjectToParamMap(params);
    requestMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto resultJson = DapSrvDexStatusRequest(operationContext()).requestToNode(requestMap);
    auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetSrvDexStatusCommand get status");

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetSrvDexStatusCommand, "exchange")
