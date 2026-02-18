#include "DapSrvDexMarketRateRequest.h"

DapSrvDexMarketRateRequest::DapSrvDexMarketRateRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvDexMarketRateRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string pair = paramGet(a_params, Dap::KeysParam::PAIR);
    std::string from = paramGet(a_params, Dap::KeysParam::FROM);
    std::string to = paramGet(a_params, Dap::KeysParam::TO);
    std::string bucket = paramGet(a_params, Dap::KeysParam::BUCKET);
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

    std::string command = "srv_dex market_rate -net " + network + " -pair " + pair;

    if(!from.empty())
        command += " -from " + from;
    if(!to.empty())
        command += " -to " + to;
    if(!bucket.empty())
        command += " -bucket " + bucket;

    return requestToNodeJSON(command, nodeUrl);
}
