#include "DapSrvDexHistoryRequest.h"

DapSrvDexHistoryRequest::DapSrvDexHistoryRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvDexHistoryRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string pair = paramGet(a_params, Dap::KeysParam::PAIR);
    std::string orderHash = paramGet(a_params, Dap::KeysParam::ORDER_HASH);
    std::string from = paramGet(a_params, Dap::KeysParam::FROM);
    std::string to = paramGet(a_params, Dap::KeysParam::TO);
    std::string bucket = paramGet(a_params, Dap::KeysParam::BUCKET);
    std::string seller = paramGet(a_params, Dap::KeysParam::SELLER);
    std::string buyer = paramGet(a_params, Dap::KeysParam::BUYER);
    std::string nodeUrl = getNodeUrl(a_params);
    std::string view = paramGet(a_params, Dap::KeysParam::VIEW);
    std::string type = paramGet(a_params, Dap::KeysParam::TYPE);
    std::string limit = paramGet(a_params, Dap::KeysParam::LIMIT);
    std::string offset = paramGet(a_params, Dap::KeysParam::OFFSET);

    if(network.empty())
    {
        return getError("The network name is not specified");
    }
    if(pair.empty() && orderHash.empty())
    {
        return getError("Either pair or order hash must be specified");
    }
    if(nodeUrl.empty())
    {
        return getError("The node url is not specified");
    }

    std::string command = "srv_dex history -net " + network;

    if(!orderHash.empty())
        command += " -order " + orderHash;
    else if(!pair.empty())
        command += " -pair " + pair;

    if(!view.empty())
        command += " -view " + view;
    if(!type.empty())
        command += " -type " + type;
    if(!from.empty())
        command += " -from " + from;
    if(!to.empty())
        command += " -to " + to;
    if(!bucket.empty())
        command += " -bucket " + bucket;
    if(!seller.empty())
        command += " -seller " + seller;
    if(!buyer.empty())
        command += " -buyer " + buyer;
    if(!limit.empty())
        command += " -limit " + limit;
    if(!offset.empty())
        command += " -offset " + offset;

    return requestToNodeJSON(command, nodeUrl);
}
