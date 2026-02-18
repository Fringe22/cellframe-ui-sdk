#include "DapNetworkStatusRequest.h"
#include "Helpers/CommandKeys.h"

DapNetworkStatusRequest::DapNetworkStatusRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapNetworkStatusRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (network.empty())
    {
        return getError("The network name is not specified");
    }
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
    {
        return getError("The node url is not specified.");
    }
    std::string command = "net -net " + network + " get status";
    return requestToNodeJSON(command, nodeUrl);
}
