#include "DapSrvDexSlippageRequest.h"

DapSrvDexSlippageRequest::DapSrvDexSlippageRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvDexSlippageRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string pair = paramGet(a_params, Dap::KeysParam::PAIR);
    std::string value = paramGet(a_params, Dap::KeysParam::VALUE);
    std::string side = paramGet(a_params, Dap::KeysParam::SIDE);
    std::string unit = paramGet(a_params, Dap::KeysParam::UNIT);
    std::string nodeUrl = getNodeUrl(a_params);

    if(network.empty())
    {
        return getError("The network name is not specified");
    }
    if(pair.empty())
    {
        return getError("The pair is not specified");
    }
    if(value.empty())
    {
        return getError("The value is not specified");
    }
    if(side.empty())
    {
        return getError("The side (buy|sell) is not specified");
    }
    if(unit.empty())
    {
        return getError("The unit (base|quote) is not specified");
    }
    if(nodeUrl.empty())
    {
        return getError("The node url is not specified");
    }

    std::string command = "srv_dex slippage -net " + network + " -pair " + pair
        + " -value " + value + " -side " + side + " -unit " + unit;

    return requestToNodeJSON(command, nodeUrl);
}
