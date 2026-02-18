#include "DapPollListRequest.h"
#include "Helpers/CommandKeys.h"

DapPollListRequest::DapPollListRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapPollListRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (net.empty())
        return getError("The network is not specified.");

    std::string command = "poll list -net " + net;

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    return requestToNodeJSON(command, nodeUrl);
}
