#include "DapXchangeTokenPairHistoryRequest.h"

DapXchangeTokenPairHistoryRequest::DapXchangeTokenPairHistoryRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapXchangeTokenPairHistoryRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string nodeUrl = getNodeUrl(a_params);
    std::string tokenFrom = paramGet(a_params, Dap::KeysParam::TOKEN_FROM);
    std::string tokenTo = paramGet(a_params, Dap::KeysParam::TOKEN_TO);

    if (network.empty()) return getError("The network name is not specified");
    if (nodeUrl.empty()) return getError("The node url is not specified.");
    if (tokenFrom.empty()) return getError("The tokenFrom is not specified.");
    if (tokenTo.empty()) return getError("The tokenTo is not specified.");

    std::string command = "srv_xchange token_pair -net " + network + " rate history"
                         " -token_from " + tokenFrom + " -token_to " + tokenTo;

    return requestToNodeJSON(command, nodeUrl);
}
