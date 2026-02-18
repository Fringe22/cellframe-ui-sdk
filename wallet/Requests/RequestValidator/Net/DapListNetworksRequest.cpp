#include "DapListNetworksRequest.h"

DapListNetworksRequest::DapListNetworksRequest()
    : DapRequestBase()
{}

DapListNetworksRequest::DapListNetworksRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapListNetworksRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);

    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string command = "net list";

    return requestToNodeJSON(command, nodeUrl);
}
