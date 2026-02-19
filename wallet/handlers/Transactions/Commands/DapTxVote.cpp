#include "DapTxVote.h"
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxVote"

DapTxVote::DapTxVote(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxVote::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string hash = data.value(Dap::KeysParam::TX_HASH).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string sourceUrl = operationContext().nodeUrl;
    std::string optionIndex = data.value(Dap::KeysParam::OPTION_IDX).toString();
    std::string cert = data.value(Dap::KeysParam::CERT_NAME).toString();

    if(sourceUrl.empty())
        return getError("DapTxVote requires parameter -sourceUrl");
    if(network.empty())
        return getError("DapTxVote requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxVote requires parameter -wallet address");
    if(hash.empty())
        return getError("DapTxVote requires parameter -hash");
    if(fee.empty())
        return getError("DapTxVote requires parameter -fee");
    if(optionIndex.empty())
        return getError("DapTxVote requires parameter -optionIndex");

    std::vector<std::string> urlList = getUrl(sourceUrl);
    if(urlList.size() == 1)
        return getError(urlList[0]);
    else if(urlList.empty())
        return getError("The node url is not specified.");

    uint16_t l_port = static_cast<uint16_t>(std::stoi(urlList[1]));
    std::string url = resolveIpFromName(urlList[0]);

    const char* l_cert_name = cert.empty() ? nullptr : cert.c_str();
    const char* l_fee_str = fee.c_str();
    const char* l_wallet_addr_str = walletAddr.c_str();
    const char* l_hash_str = hash.c_str();
    const char* l_option_idx_str = optionIndex.c_str();
    const char* l_net_str = network.c_str();
    const char* l_url_str = url.c_str();

    auto it = s_netMap.find(network);
    if(it == s_netMap.end())
        return getError("Unknown network: " + network);
    dap_chain_net_id_t l_net_id = {.uint64 = it->second.netId};
    const char* l_native_ticker = it->second.nativeTicker;

    dap_chain_addr_t* l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object* l_json_obj = dap_chain_tx_compose_poll_vote(l_net_id,
                                                             l_net_str,
                                                             l_native_ticker,
                                                             l_url_str,
                                                             l_port,
                                                             NULL,
                                                             l_hash_str,
                                                             l_cert_name,
                                                             l_fee_str,
                                                             l_wallet_addr,
                                                             l_option_idx_str);

    if(!l_json_obj)
    {
        return getError("Failed to create vote transaction");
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

REGISTER_COMMAND_WRITE(DapTxVote, "transaction")
