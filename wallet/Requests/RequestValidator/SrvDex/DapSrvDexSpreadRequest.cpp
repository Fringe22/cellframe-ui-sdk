#include "DapSrvDexSpreadRequest.h"

DapSrvDexSpreadRequest::DapSrvDexSpreadRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvDexSpreadRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string pair = paramGet(a_params, Dap::KeysParam::PAIR);
    std::string verbose = paramGet(a_params, Dap::KeysParam::VERBOSE);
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

    std::string command = "srv_dex spread -net " + network + " -pair " + pair;

    if(!verbose.empty() && verbose != "0" && verbose != "false")
        command += " -verbose";

    return requestToNodeJSON(command, nodeUrl);
}
