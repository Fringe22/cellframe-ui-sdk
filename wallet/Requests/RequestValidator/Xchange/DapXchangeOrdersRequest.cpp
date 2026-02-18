#include "DapXchangeOrdersRequest.h"

DapXchangeOrdersRequest::DapXchangeOrdersRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapXchangeOrdersRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string nodeUrl = getNodeUrl(a_params);

    if (network.empty()) return getError("The network name is not specified");
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = "srv_xchange orders -net " + network + " -head";

    return requestToNodeJSON(command, nodeUrl);
}
