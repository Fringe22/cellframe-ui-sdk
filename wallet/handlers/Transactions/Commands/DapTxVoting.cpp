#include "DapTxVoting.h"
#include "dap_chain_net_srv_voting.h"
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxVoting"

DapTxVoting::DapTxVoting(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxVoting::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string ticker = data.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string question = data.value(Dap::KeysParam::QUESTION).toString();
    std::string voteOptions = data.value(Dap::KeysParam::VOTE_OPTIONS).toString();
    std::string expire = data.value(Dap::KeysParam::EXPIRE).toString();
    std::string maxVotesCount = data.value(Dap::KeysParam::MAX_VOTES_COUNT).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string sourceUrl = operationContext().nodeUrl;

    if(sourceUrl.empty())
        return getError("DapTxVoting requires parameter -sourceUrl");
    if(network.empty())
        return getError("DapTxVoting requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxVote requires parameter -wallet address");
    if(fee.empty())
        return getError("DapTxVoting requires parameter -fee");
    if(question.empty())
        return getError("DapTxVoting requires parameter -question");
    if(voteOptions.empty())
        return getError("DapTxVoting requires parameter -voteOptions");

    std::vector<std::string> urlList = getUrl(sourceUrl);
    if(urlList.size() == 1)
        return getError(urlList[0]);
    else if(urlList.empty())
        return getError("The node url is not specified.");

    uint16_t l_port = static_cast<uint16_t>(std::stoi(urlList[1]));
    std::string url = resolveIpFromName(urlList[0]);

    const char* l_question_str = question.c_str();
    const char* l_options_list_str = voteOptions.c_str();
    const char* l_voting_expire_str = expire.empty() ? nullptr : expire.c_str();
    const char* l_max_votes_count_str = maxVotesCount.empty() ? nullptr : maxVotesCount.c_str();
    const char* l_fee_str = fee.c_str();
    const char* l_wallet_addr_str = walletAddr.c_str();
    const char* l_net_str = network.c_str();
    const char* l_token_str = ticker.empty() ? nullptr : ticker.c_str();
    const char* l_url_str = url.c_str();

    auto it = s_netMap.find(network);
    if(it == s_netMap.end())
        return getError("Unknown network: " + network);
    dap_chain_net_id_t l_net_id = {.uint64 = it->second.netId};
    const char* l_native_ticker = it->second.nativeTicker;

    bool l_is_delegated_key = data.contains(Dap::KeysParam::DELEGATED_KEY_REQUIRED);
    bool l_is_vote_changing_allowed = data.contains(Dap::KeysParam::VOTE_CHANGING_ALLOWED);

    dap_chain_addr_t* l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object* l_json_obj = dap_chain_tx_compose_poll_create(l_net_id,
                                                               l_net_str,
                                                               l_native_ticker,
                                                               l_url_str,
                                                               l_port,
                                                               NULL,
                                                               l_question_str,
                                                               l_options_list_str,
                                                               l_voting_expire_str,
                                                               l_max_votes_count_str,
                                                               l_fee_str,
                                                               l_is_delegated_key,
                                                               l_is_vote_changing_allowed,
                                                               l_wallet_addr,
                                                               l_token_str);

    if(!l_json_obj)
    {
        return getError("Failed to create voting transaction");
    }

    std::string result(json_object_to_json_string(l_json_obj));
    json_object_put(l_json_obj);
    std::string error = getJsonErrors(result);
    if(!error.empty())
    {
        return getError(error);
    }

    return result;
}

REGISTER_COMMAND_WRITE(DapTxVoting, "transaction")
