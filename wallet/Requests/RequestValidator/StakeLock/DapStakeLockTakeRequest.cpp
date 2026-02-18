#include "DapStakeLockTakeRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

DapStakeLockTakeRequest::DapStakeLockTakeRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapStakeLockTakeRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string hash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    std::string waletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);

    std::string command = "stake_lock take -net " + net + " -w " + waletName + " -tx " + hash + " -fee " + fee;

    return requestToNodeJSON(command, nodeUrl);
}
