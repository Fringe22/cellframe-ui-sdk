#include "DapNetSrvGetLimitsRequest.h"
#include "Helpers/CommandKeys.h"

DapNetSrvGetLimitsRequest::DapNetSrvGetLimitsRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapNetSrvGetLimitsRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string network = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    if (network.empty())
        return getError("The network is not specified.");

    std::string srvUid = paramGet(a_params, Dap::KeysParam::SRV_UID);
    if (srvUid.empty())
        return getError("The srv_uid is not specified.");

    std::string prHash = paramGet(a_params, Dap::KeysParam::PR_HASH);
    if (prHash.empty())
        return getError("The pr_hash is not specified.");

    std::string clHash = paramGet(a_params, Dap::KeysParam::CL_HASH);
    if (clHash.empty())
        return getError("The cl_hash is not specified.");

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty())
        return getError("The node url is not specified.");

    std::string command = "net_srv get_limits -net " + network + " -srv_uid " + srvUid
                          + " -provider_pkey_hash " + prHash + " -client_pkey_hash " + clHash;

    return requestToNodeJSON(command, nodeUrl);
}
