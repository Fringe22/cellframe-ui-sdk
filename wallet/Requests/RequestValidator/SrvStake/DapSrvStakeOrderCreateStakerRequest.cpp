#include "DapSrvStakeOrderCreateStakerRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

DapSrvStakeOrderCreateStakerRequest::DapSrvStakeOrderCreateStakerRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSrvStakeOrderCreateStakerRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);
    std::string walletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string value = paramGet(a_params, Dap::KeysParam::AMOUNT);
    std::string tax = paramGet(a_params, Dap::KeysParam::TAX);

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = "srv_stake order create staker -net " + net + " -w " + walletName + " -value " + value + " -fee " + fee + " -tax " + tax;

    std::string addr = paramGet(a_params, Dap::KeysParam::ADDR);
    if (!addr.empty())
    {
        command += " -addr " + addr;
    }

    return requestToNodeJSON(command, nodeUrl);
}
