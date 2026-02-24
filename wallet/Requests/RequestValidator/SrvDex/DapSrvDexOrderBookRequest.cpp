#include "DapSrvDexOrderBookRequest.h"

DapSrvDexOrderBookRequest::DapSrvDexOrderBookRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvDexOrderBookRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string pair = paramGet(a_params, Dap::KeysParam::PAIR);
    std::string depthStr = paramGet(a_params, Dap::KeysParam::DEPTH);
    std::string nodeUrl = getNodeUrl(a_params);

    if(network.empty())
    {
        return getError("The network name is not specified");
    }
    if(pair.empty())
    {
        return getError("The pair is not specified");
    }
    if(nodeUrl.empty())
    {
        return getError("The node url is not specified");
    }

    std::string depth = depthStr.empty() ? "10" : depthStr;
    std::string command = "srv_dex orderbook -net " + network + " -pair " + pair + " -depth " + depth;

    return requestToNodeJSON(command, nodeUrl);
}
