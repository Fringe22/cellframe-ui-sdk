#include "DapSharedHoldRequest.h"
#include "Helpers/CommandKeys.h"

DapSharedHoldRequest::DapSharedHoldRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapSharedHoldRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        nodeUrl = "local"; // Default to LOCAL_MODE if not specified

    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string walletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string token = paramGet(a_params, Dap::KeysParam::TOKEN_NAME);
    std::string value = paramGet(a_params, Dap::KeysParam::AMOUNT);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);
    std::string signsMinimum = paramGet(a_params, Dap::KeysParam::SIGNS_MINIMUM);
    std::string pkeyHashes = paramGet(a_params, Dap::KeysParam::PKEY_HASHES);
    std::string tag = paramGet(a_params, Dap::KeysParam::TAG);
    std::string hashFormat = paramGet(a_params, Dap::KeysParam::HASH_FORMAT);

    if (network.empty())
        return getError("DapSharedHoldRequest requires parameter -net");
    if (walletName.empty())
        return getError("DapSharedHoldRequest requires parameter -w");
    if (token.empty())
        return getError("DapSharedHoldRequest requires parameter -token");
    if (value.empty())
        return getError("DapSharedHoldRequest requires parameter -value");
    if (fee.empty())
        return getError("DapSharedHoldRequest requires parameter -fee");
    if (signsMinimum.empty())
        return getError("DapSharedHoldRequest requires parameter -signs_minimum");
    if (pkeyHashes.empty())
        return getError("DapSharedHoldRequest requires parameter -pkey_hashes");

    std::string command = "wallet shared hold -net " + network + " -w " + walletName + " -token " + token
                          + " -value " + value + " -fee " + fee + " -signs_minimum " + signsMinimum
                          + " -pkey_hashes " + pkeyHashes;

    if (!tag.empty())
        command += " -tag \"" + tag + "\"";
    if (!hashFormat.empty())
        command += " -H " + hashFormat;

    return requestToNodeJSON(command, nodeUrl);
}
