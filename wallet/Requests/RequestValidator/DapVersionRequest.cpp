#include "DapVersionRequest.h"

DapVersionRequest::DapVersionRequest()
    : DapRequestBase()
{}

DapVersionRequest::DapVersionRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapVersionRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);

    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string command = "version";

    return requestToNodeJSON(command, nodeUrl);
}
