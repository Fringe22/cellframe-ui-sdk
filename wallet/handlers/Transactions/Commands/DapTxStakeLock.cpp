#include "DapTxStakeLock.h"
#include "dap_chain_tx_compose.h"
#include "dap_chain_datum_tx.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxStakeLock"

DapTxStakeLock::DapTxStakeLock(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxStakeLock::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string ticker = data.value(Dap::KeysParam::TOKEN_TICKER).toString();
    std::string value = data.value(Dap::KeysParam::AMOUNT).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string timeStaking = data.value(Dap::KeysParam::TIME_STAKING).toString();
    std::string reinvest = data.value(Dap::KeysParam::REINVEST).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string sourceUrl = operationContext().nodeUrl;
    std::string chain = data.value(Dap::KeysParam::CHAIN).toString("main");

    if(sourceUrl.empty())
        return getError("DapTxStakeLock requires parameter -sourceUrl");
    if(network.empty())
        return getError("DapTxStakeLock requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxStakeLock requires parameter -wallet address");
    if(ticker.empty())
        return getError("DapTxStakeLock requires parameter -ticker");
    if(value.empty())
        return getError("DapTxStakeLock requires parameter -value");
    if(fee.empty())
        return getError("DapTxStakeLock requires parameter -fee");
    if(timeStaking.empty())
        return getError("DapTxStakeLock requires parameter -timeStaking");

    std::vector<std::string> urlList = getUrl(sourceUrl);
    if(urlList.size() == 1)
        return getError(urlList[0]);
    else if(urlList.empty())
        return getError("The node url is not specified.");

    uint16_t l_port = static_cast<uint16_t>(std::stoi(urlList[1]));
    std::string url = resolveIpFromName(urlList[0]);

    const char* l_net_name = network.c_str();
    const char* l_ticker_str = ticker.c_str();
    const char* l_coins_str = value.c_str();
    const char* l_wallet_addr_str = walletAddr.c_str();
    const char* l_cert_str = nullptr;
    const char* l_time_staking_str = timeStaking.c_str();
    const char* l_reinvest_percent_str = reinvest.empty() ? nullptr : reinvest.c_str();
    const char* l_value_fee_str = fee.c_str();
    const char* l_url_str = url.c_str();

    auto it = s_netMap.find(network);
    if(it == s_netMap.end())
        return getError("Unknown network: " + network);
    dap_chain_net_id_t l_net_id = {.uint64 = it->second.netId};
    const char* l_native_ticker = it->second.nativeTicker;

    auto chainsIt = s_chainsIdMap.find(network);
    if(chainsIt == s_chainsIdMap.end())
        return getError("Unknown network chains: " + network);
    dap_chain_id_t l_chain_id = chainsIt->second.mainChain;

    dap_chain_addr_t* l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object* l_json_obj = dap_chain_tx_compose_stake_lock_hold(l_net_id,
                                                                   l_net_name,
                                                                   l_native_ticker,
                                                                   l_url_str,
                                                                   l_port,
                                                                   NULL,
                                                                   l_chain_id,
                                                                   l_ticker_str,
                                                                   l_wallet_addr,
                                                                   l_coins_str,
                                                                   l_time_staking_str,
                                                                   l_cert_str,
                                                                   l_value_fee_str,
                                                                   l_reinvest_percent_str);

    if(!l_json_obj)
    {
        return getError("Failed to create stake lock transaction");
    }

    std::string result(json_object_to_json_string(l_json_obj));
    json_object_put(l_json_obj);
    return result;
}

REGISTER_COMMAND_WRITE(DapTxStakeLock, "transaction")
