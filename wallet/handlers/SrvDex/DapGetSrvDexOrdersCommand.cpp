#include "DapGetSrvDexOrdersCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexOrdersRequest.h"
#include "Helpers/DapRequestTypes.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetSrvDexOrdersCommand"

DapGetSrvDexOrdersCommand::DapGetSrvDexOrdersCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetSrvDexOrdersCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap requestMap = Dap::jsonObjectToParamMap(params);
    requestMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto resultJson = DapSrvDexOrdersRequest(operationContext()).requestToNode(requestMap);
    auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetSrvDexOrdersCommand get orders");

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetSrvDexOrdersCommand, "exchange")
