#include "DapSrvStakeListKeysRequest.h"
#include "Helpers/CommandKeys.h"

DapSrvStakeListKeysRequest::DapSrvStakeListKeysRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvStakeListKeysRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (net.empty()) return getError("The net is not specified.");

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = "srv_stake list keys -net " + net;

    return requestToNodeJSON(command, nodeUrl);
}
