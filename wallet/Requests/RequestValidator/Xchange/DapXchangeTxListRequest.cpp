#include "DapXchangeTxListRequest.h"

DapXchangeTxListRequest::DapXchangeTxListRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapXchangeTxListRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string nodeUrl = getNodeUrl(a_params);

    if (network.empty()) return getError("The network name is not specified");
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = "srv_xchange tx_list -net " + network;

    std::string address = paramGet(a_params, Dap::KeysParam::WALLET_ADDRESS);
    if (!address.empty())
        command += " -addr " + address + " ";

    return requestToNodeJSON(command, nodeUrl);
}
