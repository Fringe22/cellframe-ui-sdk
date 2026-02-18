#include "DapListWalletsRequest.h"

DapListWalletsRequest::DapListWalletsRequest()
    : DapRequestBase()
{}

DapListWalletsRequest::DapListWalletsRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapListWalletsRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);

    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string command = "wallet list";

    return requestToNodeJSON(command, nodeUrl);
}
