#include "DapSrvStakeOrderCreateValidatorRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

DapSrvStakeOrderCreateValidatorRequest::DapSrvStakeOrderCreateValidatorRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvStakeOrderCreateValidatorRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string valMin = paramGet(a_params, Dap::KeysParam::VALUE_MIN);
    std::string valMax = paramGet(a_params, Dap::KeysParam::VALUE_MAX);
    std::string tax = paramGet(a_params, Dap::KeysParam::TAX);
    std::string certName = paramGet(a_params, Dap::KeysParam::CERT_NAME);

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = "srv_stake order create validator -net " + net + " -value_min " + valMin + " -value_max " + valMax + " -tax " + tax + " -cert " + certName;

    return requestToNodeJSON(command, nodeUrl);
}
