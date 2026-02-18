#include "DapPollCreateRequest.h"
#include "CellframeNode.h"
#include "Helpers/CommandKeys.h"

DapPollCreateRequest::DapPollCreateRequest(const OperationContext& context)
    : DapRequestBase(context)
{}

Dap::DapJsonResult DapPollCreateRequest::requestToNode(const Dap::ParamMap& a_params)
{
    std::string net = paramGet(a_params, Dap::KeysParam::NETWORK_NAME);
    std::string waletName = paramGet(a_params, Dap::KeysParam::WALLET_NAME);
    std::string question = paramGet(a_params, Dap::KeysParam::QUESTION);
    std::string voteOption = paramGet(a_params, Dap::KeysParam::VOTE_OPTIONS);
    std::string fee = paramGet(a_params, Dap::KeysParam::FEE);

    std::string command = "poll create -net " + net + " -w " + waletName + " -question " + question + " -options " + voteOption + " -fee " + fee;

    if (a_params.find(Dap::KeysParam::EXPIRE) != a_params.end())
    {
        std::string val = paramGet(a_params, Dap::KeysParam::EXPIRE);
        command += " -expire " + val;
    }
    if (a_params.find(Dap::KeysParam::MAX_VOTES_COUNT) != a_params.end())
    {
        std::string val = paramGet(a_params, Dap::KeysParam::MAX_VOTES_COUNT);
        command += " -max_votes_count " + val;
    }
    if (a_params.find(Dap::KeysParam::DELEGATED_KEY_REQUIRED) != a_params.end())
    {
        command += " -delegated_key_required ";
    }
    if (a_params.find(Dap::KeysParam::VOTE_CHANGING_ALLOWED) != a_params.end())
    {
        command += " -vote_changing_allowed";
    }

    std::string nodeUrl = getNodeUrl(a_params);
    if (nodeUrl.empty()) return getError("The node url is not specified.");

    return requestToNodeJSON(command, nodeUrl);
}
