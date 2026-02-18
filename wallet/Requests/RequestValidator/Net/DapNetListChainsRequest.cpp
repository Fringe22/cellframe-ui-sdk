#include "DapNetListChainsRequest.h"

DapNetListChainsRequest::DapNetListChainsRequest()
    : DapRequestBase()
{}

DapNetListChainsRequest::DapNetListChainsRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapNetListChainsRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);

    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string command = "net list chains";

    return requestToNodeJSON(command, nodeUrl);
}
