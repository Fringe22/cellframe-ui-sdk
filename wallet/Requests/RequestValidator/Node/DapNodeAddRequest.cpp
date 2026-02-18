#include "DapNodeAddRequest.h"
#include "Helpers/CommandKeys.h"

DapNodeAddRequest::DapNodeAddRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapNodeAddRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string nodeUrl = getNodeUrl(a_params);
    std::string port = paramGet(a_params, Dap::KeysParam::PORT);

    if (network.empty()) return getError("The network name is not specified");
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = "node add -net " + network;
    if (!port.empty())
        command += " -port " + port;

    return requestToNodeJSON(command, nodeUrl);
}
