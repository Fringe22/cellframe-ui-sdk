#include "DapNetSrvFindOrderRequest.h"
#include "Helpers/CommandKeys.h"

DapNetSrvFindOrderRequest::DapNetSrvFindOrderRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapNetSrvFindOrderRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (network.empty())
        return getError("The network name is not specified");

    std::string command = "net_srv -net " + network + " order find";

    std::string value = paramGet(a_params, Dap::KeysParam::DIRECTION);
    if (!value.empty())
        command += " -direction " + value;

    value = paramGet(a_params, Dap::KeysParam::SRV_UID);
    if (!value.empty())
        command += " -srv_uid " + value;

    value = paramGet(a_params, Dap::KeysParam::UNIT);
    if (!value.empty())
        command += " -price_unit " + value;

    value = paramGet(a_params, Dap::KeysParam::TOKEN_NAME);
    if (!value.empty())
        command += " -price_token " + value;

    value = paramGet(a_params, Dap::KeysParam::PRICE_MIN);
    if (!value.empty())
        command += " -price_min " + value;

    value = paramGet(a_params, Dap::KeysParam::PRICE_MAX);
    if (!value.empty())
        command += " -price_max " + value;

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    return requestToNodeJSON(command, nodeUrl);
}
