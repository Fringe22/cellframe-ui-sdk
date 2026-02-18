#include "DapTxCondCreateRequest.h"
#include "Helpers/CommandKeys.h"

DapTxCondCreateRequest::DapTxCondCreateRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapTxCondCreateRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string token = paramGet(a_params, Dap::KeysParam::TOKEN_NAME);
    std::string waletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string cert = paramGet(a_params, Dap::KeysParam::CERT_NAME);
    std::string pkeyHash = paramGet(a_params, Dap::KeysParam::PKEY_HASH);
    std::string value = paramGet(a_params, Dap::KeysParam::AMOUNT);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);
    std::string unit = paramGet(a_params, Dap::KeysParam::UNIT);
    std::string srv_uid = paramGet(a_params, Dap::KeysParam::SRV_UID);

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    std::string command;
    if (!pkeyHash.empty()) {
        command = "tx_cond_create -net " + net + " -token " + token + " -w " + waletName +
                  " -pkey " + pkeyHash + " -value " + value + " -fee " + fee +
                  " -unit " + unit + " -srv_uid " + srv_uid;
    } else {
        command = "tx_cond_create -net " + net + " -token " + token + " -w " + waletName +
                  " -cert " + cert + " -value " + value + " -fee " + fee +
                  " -unit " + unit + " -srv_uid " + srv_uid;
    }

    return requestToNodeJSON(command, nodeUrl);
}
