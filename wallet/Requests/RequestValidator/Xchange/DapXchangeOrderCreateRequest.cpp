#include "DapXchangeOrderCreateRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

DapXchangeOrderCreateRequest::DapXchangeOrderCreateRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapXchangeOrderCreateRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string token_sell = paramGet(a_params, Dap::KeysParam::TOKEN_SELL);
    std::string token_buy = paramGet(a_params, Dap::KeysParam::TOKEN_BUY);
    std::string waletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string amount = paramGet(a_params, Dap::KeysParam::AMOUNT);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);
    std::string rate = paramGet(a_params, Dap::KeysParam::RATE);

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command = "srv_xchange order create -net " + net + " -token_sell " + token_sell + " -token_buy " + token_buy + " -w " + waletName + " -value " + amount + " -rate " + rate + " -fee " + fee;

    return requestToNodeJSON(command, nodeUrl);
}
