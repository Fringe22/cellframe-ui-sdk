#include "DapGetNetworkStatusCommand.h"
#include "Response/DapNetworkStatusResponse.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetNetworkStatusCommand"

DapGetNetworkStatusCommand::DapGetNetworkStatusCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetNetworkStatusCommand::executeCommand(const DapJsonObject& params)
{
    if(isShuttingDown())
    {
        dapWarning() << "[" << name() << "] Aborting executeCommand - application is shutting down";
        DapJsonObject errorObj;
        errorObj.insert(ERROR_KEY, std::string("Network status request aborted - application shutting down"));
        return DapJsonValue(errorObj);
    }

    DapJsonObject p = params;
    p.insert(Dap::KeysParam::NODE_URL, nodeUrl());

    std::string errorMsg;
    auto result = DapNetworkStatusResponse().getNetworkStatus(Dap::jsonObjectToParamMap(p), &errorMsg);

    DapJsonObject resultObj;
    resultObj.insert(NAME, result.network);
    resultObj.insert(STATE, result.currantState);
    resultObj.insert(TARGET_STATE, result.targetState);
    resultObj.insert(NODE_ADDRESS, result.currentAddress);
    resultObj.insert(ACTIVE_LINKS_COUNT, result.activeLinks);
    resultObj.insert(LINKS_COUNT, result.totalLinks);

    DapJsonObject responseObj;
    responseObj.insert(RESULT_KEY, DapJsonValue(resultObj));
    return DapJsonValue(responseObj);
}

void DapGetNetworkStatusCommand::forceStopAllOperations()
{
    dapDebug() << "[" << name() << "] forceStopAllOperations() called - stopping network status request";
    m_shuttingDown = true;
}

REGISTER_COMMAND_READ(DapGetNetworkStatusCommand, "network")
