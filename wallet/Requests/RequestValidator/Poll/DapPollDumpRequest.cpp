#include "DapPollDumpRequest.h"
#include "Helpers/CommandKeys.h"

DapPollDumpRequest::DapPollDumpRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapPollDumpRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string hash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    if (hash.empty() || net.empty())
        return getError("No argument");

    std::string command = "poll dump -net " + net + " -hash " + hash;

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    return requestToNodeJSON(command, nodeUrl);
}
