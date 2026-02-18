#include "DapRemoveChainsRequest.h"
#include "Helpers/CommandKeys.h"

DapRemoveChainsRequest::DapRemoveChainsRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapRemoveChainsRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string nodeUrl = getNodeUrl(a_params);

    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string command = "remove -chains";
    if (network.empty())
        command += " -all";
    else
        command += " -net " + network;

    return requestToNodeJSON(command, nodeUrl);
}
