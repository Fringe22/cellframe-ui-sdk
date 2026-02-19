#include "DapGetSrvDexOrderBookCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexOrderBookRequest.h"
#include "Helpers/DapRequestTypes.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetSrvDexOrderBookCommand"

DapGetSrvDexOrderBookCommand::DapGetSrvDexOrderBookCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetSrvDexOrderBookCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap requestMap = Dap::jsonObjectToParamMap(params);
    requestMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto resultJson = DapSrvDexOrderBookRequest(operationContext()).requestToNode(requestMap);
    auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetSrvDexOrderBookCommand get orderbook");

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetSrvDexOrderBookCommand, "exchange")
