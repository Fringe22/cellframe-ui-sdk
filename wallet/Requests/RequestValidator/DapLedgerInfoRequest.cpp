#include "DapLedgerInfoRequest.h"
#include "Helpers/CommandKeys.h"

DapLedgerInfoRequest::DapLedgerInfoRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapLedgerInfoRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (network.empty()) return getError("The network is not specified.");

    std::string hash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    if (hash.empty()) return getError("The tx_hash is not specified.");

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = "ledger info -hash " + hash + " -net " + network;

    return requestToNodeJSON(command, nodeUrl);
}
