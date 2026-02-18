#include "DapWalletSharedListRequest.h"
#include "Helpers/CommandKeys.h"

DapWalletSharedListRequest::DapWalletSharedListRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapWalletSharedListRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string pkeyHash = paramGet(a_params, Dap::KeysParam::PKEY_HASH);
    std::string addr = paramGet(a_params, Dap::KeysParam::ADDR);
    std::string walletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string certName = paramGet(a_params, Dap::KeysParam::CERT_NAME);
    std::string localOnly = paramGet(a_params, Dap::KeysParam::LOCAL_ONLY);
    std::string hashFormat = paramGet(a_params, Dap::KeysParam::HASH_FORMAT);

    std::string command = "wallet shared list";

    if (!network.empty())
        command += " -net " + network;
    if (!pkeyHash.empty())
        command += " -pkey " + pkeyHash;
    if (!addr.empty())
        command += " -addr " + addr;
    if (!walletName.empty())
        command += " -w " + walletName;
    if (!certName.empty())
        command += " -cert " + certName;
    if (!localOnly.empty())
        command += " -local";
    if (!hashFormat.empty())
        command += " -H " + hashFormat;

    return requestToNodeJSON(command, nodeUrl);
}
