#include "DapSrvStakeRemove.h"

DapSrvStakeRemove::DapSrvStakeRemove(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapSrvStakeRemove::executeCommand(const DapJsonObject& params)
{
    DapAbstractCommand::executeCommand(params);
    (void)params;
    DapJsonObject resultObj;
    return DapJsonValue(resultObj);
}
