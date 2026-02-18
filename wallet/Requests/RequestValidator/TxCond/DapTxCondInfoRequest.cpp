#include "DapTxCondInfoRequest.h"
#include "Helpers/CommandKeys.h"

DapTxCondInfoRequest::DapTxCondInfoRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapTxCondInfoRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if(net.empty())
        return getError("The net is not specified.");

    std::string txHash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    if(txHash.empty())
        return getError("The tx hash is not specified.");

    std::string nodeUrl = getNodeUrl(a_params);
    if(nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string command = "tx_cond info -net " + net + " -tx " + txHash;

    // Optional parameter: hash format
    std::string hashFormat = paramGet(a_params, Dap::KeysParam::HASH_FORMAT);
    if(!hashFormat.empty())
    {
        command += " -H " + hashFormat;
    }

    return requestToNodeJSON(command, nodeUrl);
}
