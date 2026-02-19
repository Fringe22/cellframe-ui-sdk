#include "DapNetworkGoToCommand.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Net/DapNetGoRequest.h"
#include "Helpers/DapRequestTypes.h"
#include "Requests/DapRequestBase.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapNetworkGoToCommand"

DapNetworkGoToCommand::DapNetworkGoToCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapNetworkGoToCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject p = params;
    p.insert(Dap::KeysParam::NODE_URL, nodeUrl());

    auto resultJson = DapNetGoRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(p));
    auto resultStruct = DapRequestBase::getJsonResultDoc(resultJson, "DapGetXchangeOrdersList get orders");

    std::string network, current, start;

    if(resultStruct.result.isArray() && !resultStruct.result.toArray().isEmpty()
        && resultStruct.result.toArray().at(0).isObject())
    {
        DapJsonObject resultObject = resultStruct.result.toArray().at(0).toObject();
        network = resultObject.value("net").toString();
        current = resultObject.value("current").toString();
        start = resultObject.value("to").toString();
    }

    DapJsonObject resultObj;
    if(network.empty() || current.empty() || start.empty())
    {
        resultObj.insert(RESULT_KEY, DapJsonValue());
        return DapJsonValue(resultObj);
    }

    DapJsonObject dataObj;
    dataObj.insert(NETWORK_NAME, network);
    dataObj.insert(STATE, current);
    dataObj.insert(TARGET_STATE, start);
    resultObj.insert(RESULT_KEY, DapJsonValue(dataObj));
    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapNetworkGoToCommand, "network")
