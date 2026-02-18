#include "DapXchangePurchaseRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

DapXchangePurchaseRequest::DapXchangePurchaseRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapXchangePurchaseRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string hash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    std::string waletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);
    std::string amount = paramGet(a_params, Dap::KeysParam::AMOUNT);

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = "srv_xchange purchase -order " + hash + " -net " + net + " -w " + waletName + " -value " + amount + " -fee " + fee;

    return requestToNodeJSON(command, nodeUrl);
}
