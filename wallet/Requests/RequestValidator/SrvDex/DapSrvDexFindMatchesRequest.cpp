#include "DapSrvDexFindMatchesRequest.h"

DapSrvDexFindMatchesRequest::DapSrvDexFindMatchesRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvDexFindMatchesRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string orderHash = paramGet(a_params, Dap::KeysParam::ORDER_HASH);
    std::string walletAddress = paramGet(a_params, Dap::KeysParam::WALLET_ADDRESS);
    std::string nodeUrl = getNodeUrl(a_params);

    if(network.empty())
    {
        return getError("The network name is not specified");
    }
    if(orderHash.empty())
    {
        return getError("The order hash is not specified");
    }
    if(walletAddress.empty())
    {
        return getError("The wallet address is not specified");
    }
    if(nodeUrl.empty())
    {
        return getError("The node url is not specified");
    }

    std::string command = "srv_dex find_matches -net " + network
        + " -order " + orderHash + " -addr " + walletAddress;

    return requestToNodeJSON(command, nodeUrl);
}
