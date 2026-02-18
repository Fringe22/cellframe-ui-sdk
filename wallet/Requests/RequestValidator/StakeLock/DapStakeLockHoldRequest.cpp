#include "DapStakeLockHoldRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

DapStakeLockHoldRequest::DapStakeLockHoldRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapStakeLockHoldRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string token = paramGet(a_params, Dap::KeysParam::TOKEN_NAME);
    std::string waletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string timeStaking = paramGet(a_params, Dap::KeysParam::TIME_STAKING);
    std::string value = paramGet(a_params, Dap::KeysParam::AMOUNT);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);
    std::string reinvest = paramGet(a_params, Dap::KeysParam::REINVEST);

    std::string command = "stake_lock hold -net " + net + " -w " + waletName + " -time_staking " + timeStaking + " -token " + token + " -value " + value + " -reinvest " + reinvest + " -fee " + fee;

    return requestToNodeJSON(command, nodeUrl);
}
