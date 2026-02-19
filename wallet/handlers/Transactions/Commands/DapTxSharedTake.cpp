#include "DapTxSharedTake.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

extern "C"
{
#include "dap_chain_tx_compose.h"
}

#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxSharedTake"

DapTxSharedTake::DapTxSharedTake(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxSharedTake::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string txHash = data.value(Dap::KeysParam::TX_HASH).toString();
    std::string toAddr = data.value(Dap::KeysParam::ADDR).toString();
    std::string value = data.value(Dap::KeysParam::AMOUNT).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string sourceUrl = operationContext().nodeUrl;

    if(sourceUrl.empty())
        return getError("DapTxSharedTake requires parameter -sourceUrl");
    if(network.empty())
        return getError("DapTxSharedTake requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxSharedTake requires parameter -wallet address");
    if(txHash.empty())
        return getError("DapTxSharedTake requires parameter -tx");
    if(toAddr.empty())
        return getError("DapTxSharedTake requires parameter -to_addr");
    if(value.empty())
        return getError("DapTxSharedTake requires parameter -value");
    if(fee.empty())
        return getError("DapTxSharedTake requires parameter -fee");

    std::vector<std::string> urlList = getUrl(sourceUrl);
    if(urlList.size() == 1)
        return getError(urlList[0]);
    else if(urlList.empty())
        return getError("The node url is not specified.");

    uint16_t l_port = static_cast<uint16_t>(std::stoi(urlList[1]));
    std::string url = resolveIpFromName(urlList[0]);

    const char* l_net_name = network.c_str();
    const char* l_url_str = url.c_str();
    const char* l_wallet_addr_str = walletAddr.c_str();
    const char* l_tx_hash_str = txHash.c_str();
    const char* l_value_str = value.c_str();
    const char* l_fee_str = fee.c_str();
    const char* l_to_addr_str = toAddr.c_str();

    auto it = s_netMap.find(network);
    if(it == s_netMap.end())
        return getError("Unknown network: " + network);
    dap_chain_net_id_t l_net_id = {.uint64 = it->second.netId};
    const char* l_native_ticker = it->second.nativeTicker;

    dap_chain_addr_t* l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);
    const char* l_cert_path = nullptr;

    json_object* l_json_obj = dap_chain_tx_compose_wallet_shared_take(l_net_id,
                                                                      l_net_name,
                                                                      l_native_ticker,
                                                                      l_url_str,
                                                                      l_port,
                                                                      l_cert_path,
                                                                      l_wallet_addr,
                                                                      l_tx_hash_str,
                                                                      l_value_str,
                                                                      l_fee_str,
                                                                      l_to_addr_str);

    if(!l_json_obj)
    {
        return getError("Failed to create shared take transaction");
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

REGISTER_COMMAND_WRITE(DapTxSharedTake, "transaction")
