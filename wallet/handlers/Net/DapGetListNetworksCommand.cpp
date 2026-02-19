#include "DapGetListNetworksCommand.h"
#include "Factory/CommandRegistration.h"
#include "RequestValidator/Net/DapListNetworksRequest.h"
#include "Helpers/DapRequestTypes.h"
#include "Requests/DapRequestBase.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetListNetworksCommand"

DapGetListNetworksCommand::DapGetListNetworksCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetListNetworksCommand::executeCommand(const DapJsonObject& params)
{
    DapJsonObject p = params;
    p.insert(Dap::KeysParam::NODE_URL, nodeUrl());

    auto respondResult = DapListNetworksRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(p));
    auto respond = DapRequestBase::getJsonResultDoc(respondResult, "net list");

    if(!respond.error.empty())
    {
        dapWarning() << "Get net list. Error:" << respond.error;
    }

    if(respond.result.isArray() && !respond.result.toArray().isEmpty()
        && respond.result.toArray().at(0).isObject())
    {
        DapJsonObject networksObject = respond.result.toArray().at(0).toObject();
        DapJsonArray resultArr = networksObject.value("networks").toArray();

        DapJsonObject resultObject;
        resultObject.insert(RESULT_KEY, DapJsonValue(resultArr));
        return DapJsonValue(resultObject);
    }

    return DapJsonValue();
}

REGISTER_COMMAND_READ(DapGetListNetworksCommand, "network")
