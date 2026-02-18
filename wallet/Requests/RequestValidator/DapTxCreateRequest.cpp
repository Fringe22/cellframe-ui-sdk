#include "DapTxCreateRequest.h"
#include "Helpers/CommandKeys.h"

DapTxCreateRequest::DapTxCreateRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapTxCreateRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string wallet_name = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string address = paramGet(a_params, Dap::KeysParam::ADDR);
    std::string token = paramGet(a_params, Dap::KeysParam::TOKEN_NAME);
    std::string value = paramGet(a_params, Dap::KeysParam::AMOUNT);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);

    std::string command = "tx_create -net " + net + " -from_wallet " + wallet_name +
                         " -to_addr " + address + " -token " + token +
                         " -value " + value + " -fee " + fee + " ";

    return requestToNodeJSON(command, nodeUrl);
}
