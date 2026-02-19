#include "DapNetIdCommand.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Net/DapNetworkIdRequest.h"
#include "Helpers/DapRequestTypes.h"
#include "Requests/DapRequestBase.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapNetIdCommand"

DapNetIdCommand::DapNetIdCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapNetIdCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject p = params;
    p.insert(Dap::KeysParam::NODE_URL, nodeUrl());

    auto respond = DapNetworkIdRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(p));
    auto respondStruct = DapRequestBase::getJsonResultDoc(respond, "ledger info");

    DapJsonObject result;

    auto getError = [this](const std::string& message) -> DapJsonValue
    {
        dapDebug() << "[DapNetIdCommand] Error:" << message;
        DapJsonObject resultObj;
        resultObj.insert(ERROR_KEY, message);
        return DapJsonValue(resultObj);
    };

    if(!respondStruct.error.empty())
    {
        return getError(respondStruct.error);
    }

    if(respondStruct.result.isArray() && !respondStruct.result.toArray().isEmpty())
    {
        result = respondStruct.result.toArray().at(0).toObject();
    }

    std::string id = result.value("id").toString();
    std::string network = result.value("network").toString();

    if(id.empty())
        return getError("The answer may have changed. The id was not found.");
    if(network.empty())
        return getError("The answer may have changed. The network was not found.");

    DapJsonObject resultObj;
    DapJsonObject data;
    data.insert("network", network);
    data.insert("id", id);
    resultObj.insert(RESULT_KEY, DapJsonValue(data));

    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapNetIdCommand, "network")
