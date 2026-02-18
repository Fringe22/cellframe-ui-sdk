#include "DapSrvStakeInvalidateRequest.h"
#include "Helpers/CommandKeys.h"

DapSrvStakeInvalidateRequest::DapSrvStakeInvalidateRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvStakeInvalidateRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string hash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    std::string waletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);

    std::string command = "srv_stake invalidate -net " + net + " -tx " + hash + " -w " + waletName + " -fee " + fee;

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    return requestToNodeJSON(command, nodeUrl);
}
