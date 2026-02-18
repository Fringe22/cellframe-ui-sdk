#include "DapNodeDelRequest.h"
#include "Helpers/CommandKeys.h"

DapNodeDelRequest::DapNodeDelRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapNodeDelRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string nodeUrl = getNodeUrl(a_params);
    std::string address = paramGet(a_params, Dap::KeysParam::ADDR);

    if (network.empty()) return getError("The network name is not specified");
    if (nodeUrl.empty()) return getError("The node url is not specified.");
    if (address.empty()) return getError("The address is not specified.");

    std::string command = "node del -net " + network + " -addr " + address;

    return requestToNodeJSON(command, nodeUrl);
}
