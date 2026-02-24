#include "DapSrvDexStatusRequest.h"

DapSrvDexStatusRequest::DapSrvDexStatusRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvDexStatusRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string pair = paramGet(a_params, Dap::KeysParam::PAIR);
    std::string seller = paramGet(a_params, Dap::KeysParam::SELLER);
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

    std::string command = "srv_dex status -net " + network + " -pair " + pair;

    if(!seller.empty())
        command += " -seller " + seller;

    return requestToNodeJSON(command, nodeUrl);
}
