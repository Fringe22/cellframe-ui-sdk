#include "DapMempoolCheckRequest.h"
#include "Helpers/CommandKeys.h"

DapMempoolCheckRequest::DapMempoolCheckRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapMempoolCheckRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string hash = paramGet(a_params, Dap::KeysParam::TX_HASH);

    if (net.empty() || hash.empty())
        return getError("No argument.");

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string command = "mempool check -net " + net + " -datum " + hash;

    return requestToNodeJSON(command, nodeUrl);
}
