#include "DapRemoveGDBRequest.h"

DapRemoveGDBRequest::DapRemoveGDBRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapRemoveGDBRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string command = "remove -gdb";

    return requestToNodeJSON(command, nodeUrl);
}
