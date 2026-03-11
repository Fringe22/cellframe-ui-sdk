#include "DapMempoolListRequest.h"
#include "Helpers/CommandKeys.h"

DapMempoolListRequest::DapMempoolListRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapMempoolListRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string chain = paramGet(a_params, Dap::KeysParam::CHAIN);
    std::string nodeUrl = getNodeUrl(a_params);
    std::string addr = paramGet(a_params, Dap::KeysParam::ADDR);
    std::string walletAddr = paramGet(a_params, Dap::KeysParam::WALLET_ADDRESS);

    if (nodeUrl.empty()) return getError("The node url is not specified.");
    if (network.empty()) return getError("The network name is not specified");

    std::string command = "mempool list -net " + network;

    if (!addr.empty() || !walletAddr.empty())
    {
        std::string address = addr.empty() ? walletAddr : addr;
        command += " -addr " + address;
    }

    if (!chain.empty())
        command += " -chain " + chain;

    auto result = requestToNodeJSON(command, nodeUrl);

    return result;
}
