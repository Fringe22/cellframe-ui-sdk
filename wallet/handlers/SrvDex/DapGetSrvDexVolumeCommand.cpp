#include "DapGetSrvDexVolumeCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexVolumeRequest.h"
#include "Helpers/DapRequestTypes.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetSrvDexVolumeCommand"

DapGetSrvDexVolumeCommand::DapGetSrvDexVolumeCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetSrvDexVolumeCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap requestMap = Dap::jsonObjectToParamMap(params);
    requestMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto resultJson = DapSrvDexVolumeRequest(operationContext()).requestToNode(requestMap);
    auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetSrvDexVolumeCommand get volume");

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetSrvDexVolumeCommand, "exchange")
