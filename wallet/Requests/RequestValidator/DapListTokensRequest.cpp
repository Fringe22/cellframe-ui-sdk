#include "DapListTokensRequest.h"
#include "Helpers/CommandKeys.h"

DapListTokensRequest::DapListTokensRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapListTokensRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (network.empty())
    {
        return getError("The network name is not specified");
    }
    std::string command = "ledger list coins -net " + network;

    std::string nodeUrl = getNodeUrl(a_params);

    if (nodeUrl.empty())
    {
        return getError("The node url is not specified.");
    }

    return requestToNodeJSON(command, nodeUrl);
}
