#include "DapSrvStakeRewardRequest.h"
#include "Helpers/CommandKeys.h"

DapSrvStakeRewardRequest::DapSrvStakeRewardRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvStakeRewardRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (net.empty()) return getError("The net is not specified.");

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string nodeAddr = paramGet(a_params, Dap::KeysParam::ADDR);
    if (nodeAddr.empty()) return getError("The node addr is not specified.");

    std::string command = "srv_stake reward -net " + net + " -node_addr " + nodeAddr + " -brief";

    return requestToNodeJSON(command, nodeUrl);
}
