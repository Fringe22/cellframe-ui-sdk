#include "DapExitRequest.h"

DapExitRequest::DapExitRequest()
    : DapRequestBase()
{}

DapExitRequest::DapExitRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapExitRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);

    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string command = "exit";

    return requestToNodeJSON(command, nodeUrl);
}
