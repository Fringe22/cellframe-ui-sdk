#include "DapBlockListSignedInfoRequest.h"
#include "Helpers/CommandKeys.h"

DapBlockListSignedInfoRequest::DapBlockListSignedInfoRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapBlockListSignedInfoRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (network.empty()) return getError("The network is not specified.");

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string pKeyHash = paramGet(a_params, Dap::KeysParam::PKEY_HASH);
    if (pKeyHash.empty()) return getError("The pkey hash is not specified.");

    std::string command = "block list signed -net " + network + " -chain main -pkey_hash " + pKeyHash;

    return requestToNodeJSON(command, nodeUrl);
}
