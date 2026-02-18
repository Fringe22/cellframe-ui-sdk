#include "DapNetGoRequest.h"
#include "Helpers/CommandKeys.h"

DapNetGoRequest::DapNetGoRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapNetGoRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string nodeUrl = getNodeUrl(a_params);
    std::string netActiveType = paramGet(a_params, Dap::KeysParam::NETWORK_ACTIVE_TYPE);

    if (network.empty()) return getError("The network name is not specified");
    if (nodeUrl.empty()) return getError("The node url is not specified.");
    if (netActiveType.empty()) return getError("The netActiveType is not specified.");

    std::string command = "net -net " + network + " go " + netActiveType;

    return requestToNodeJSON(command, nodeUrl);
}
