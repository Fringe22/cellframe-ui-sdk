#include "DapPollVoteRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

DapPollVoteRequest::DapPollVoteRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapPollVoteRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string waletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string hash = paramGet(a_params, Dap::KeysParam::TX_HASH);
    std::string optionIdx = paramGet(a_params, Dap::KeysParam::OPTION_IDX);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);

    std::string command = "poll vote -net " + net + " -w " + waletName + " -hash " + hash + " -option_idx " + optionIdx + " -fee " + fee;

    if (a_params.find(Dap::KeysParam::CERT_NAME) != a_params.end())
    {
        std::string cert = paramGet(a_params, Dap::KeysParam::CERT_NAME);
        command += " -cert " + cert;
    }

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    return requestToNodeJSON(command, nodeUrl);
}
