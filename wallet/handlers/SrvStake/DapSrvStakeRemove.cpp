#include "DapSrvStakeRemove.h"
#include "Factory/CommandRegistration.h"

DapSrvStakeRemove::DapSrvStakeRemove(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapSrvStakeRemove::executeCommand(const DapJsonObject& params)
{
    (void)params;
    DapJsonObject resultObj;
    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapSrvStakeRemove, "staking")
