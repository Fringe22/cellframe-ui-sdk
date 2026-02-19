#include "DapGetSrvDexMarketRateCommand.h"
#include "Factory/CommandRegistration.h"
#include "Requests/RequestValidator/SrvDex/DapSrvDexMarketRateRequest.h"
#include "Helpers/DapRequestTypes.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetSrvDexMarketRateCommand"

DapGetSrvDexMarketRateCommand::DapGetSrvDexMarketRateCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetSrvDexMarketRateCommand::executeCommand(const DapJsonObject& params)
{
    Dap::ParamMap requestMap = Dap::jsonObjectToParamMap(params);
    requestMap[Dap::KeysParam::NODE_URL] = nodeUrl();

    auto resultJson = DapSrvDexMarketRateRequest(operationContext()).requestToNode(requestMap);
    auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetSrvDexMarketRateCommand get market_rate");

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, resultStruct.result);

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetSrvDexMarketRateCommand, "exchange")
