#include "DapSrvStakeDelegateRequest.h"
#include "Helpers/CommandKeys.h"

DapSrvStakeDelegateRequest::DapSrvStakeDelegateRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvStakeDelegateRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string wallet_name = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string cert_name = paramGet(a_params, Dap::KeysParam::CERT_NAME);
    std::string value = paramGet(a_params, Dap::KeysParam::AMOUNT);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);

    std::string command = "srv_stake delegate -cert " + cert_name + " -net " + net + " -w " + wallet_name + " -value " + value + " -fee " + fee;

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    return requestToNodeJSON(command, nodeUrl);
}
