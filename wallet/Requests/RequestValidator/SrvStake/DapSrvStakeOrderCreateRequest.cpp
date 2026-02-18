#include "DapSrvStakeOrderCreateRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

DapSrvStakeOrderCreateRequest::DapSrvStakeOrderCreateRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvStakeOrderCreateRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);
    std::string cert = paramGet(a_params, Dap::KeysParam::CERT_NAME);

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = "srv_stake order create -net " + net + " -value " + fee + " -cert " + cert;

    return requestToNodeJSON(command, nodeUrl);
}
