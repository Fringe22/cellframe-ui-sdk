#include "DapTxHistoryRequest.h"
#include "Helpers/CommandKeys.h"

DapTxHistoryRequest::DapTxHistoryRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapTxHistoryRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string address = paramGet(a_params, Dap::KeysParam::ADDR);
    std::string walletAddr = paramGet(a_params, Dap::KeysParam::WALLET_ADDRESS);
    std::string nodeUrl = getNodeUrl(a_params);

    if (nodeUrl.empty())
    {
        return getError("The node url is not specified.");
    }

    if (network.empty())
    {
        return getError("The network name is not specified");
    }

    if (!address.empty() || !walletAddr.empty())
    {
        if (!walletAddr.empty() && address.empty())
        {
            address = walletAddr;
        }
    }
    if (address.empty())
    {
        return getError("The address is not specified");
    }

    std::string command = "tx_history -net " + network + " -addr " + address;

    // Add pagination parameters if specified
    if (a_params.find(Dap::KeysParam::LIMIT) != a_params.end())
    {
        command += " -limit " + paramGet(a_params, Dap::KeysParam::LIMIT);
    }
    if (a_params.find(Dap::KeysParam::OFFSET) != a_params.end())
    {
        command += " -offset " + paramGet(a_params, Dap::KeysParam::OFFSET);
    }

    return requestToNodeJSON(command, nodeUrl);
}
