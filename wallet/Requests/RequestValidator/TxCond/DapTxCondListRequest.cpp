#include "DapTxCondListRequest.h"
#include "Helpers/CommandKeys.h"

DapTxCondListRequest::DapTxCondListRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapTxCondListRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (net.empty())
        return getError("The net is not specified.");

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    // One of wallet, address or pkey must be specified
    std::string walletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string walletAddr = paramGet(a_params, Dap::KeysParam::ADDR);
    std::string pkeyHash = paramGet(a_params, Dap::KeysParam::PKEY_HASH);

    std::string command = "tx_cond list -net " + net;

    if (!walletName.empty())
    {
        command += " -w " + walletName;
    }
    else if (!walletAddr.empty())
    {
        command += " -addr " + walletAddr;
    }
    else if (!pkeyHash.empty())
    {
        command += " -pkey " + pkeyHash;
    }
    else
    {
        return getError("One of wallet, address or pkey must be specified.");
    }

    // Optional parameter: status
    std::string status = paramGet(a_params, Dap::KeysParam::STATUS);
    if (!status.empty())
    {
        command += " -status " + status;
    }

    // Optional parameter: hash format
    std::string hashFormat = paramGet(a_params, Dap::KeysParam::HASH_FORMAT);
    if (!hashFormat.empty())
    {
        command += " -H " + hashFormat;
    }

    // Optional parameter: filter by condition pkey hash
    std::string pkeyCert = paramGet(a_params, Dap::KeysParam::PKEY_CERT);
    if (!pkeyCert.empty())
    {
        command += " -pkey_cert " + pkeyCert;
    }

    return requestToNodeJSON(command, nodeUrl);
}
