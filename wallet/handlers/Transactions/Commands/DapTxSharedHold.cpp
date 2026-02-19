#include "DapTxSharedHold.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

extern "C"
{
#include "dap_chain_tx_compose.h"
}

#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxSharedHold"

DapTxSharedHold::DapTxSharedHold(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxSharedHold::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string ticker = data.value(Dap::KeysParam::TOKEN_TICKER).toString();
    std::string value = data.value(Dap::KeysParam::AMOUNT).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string signsMinimum = data.value(Dap::KeysParam::SIGNS_MINIMUM).toString();
    std::string pkeyHashes = data.value(Dap::KeysParam::PKEY_HASHES).toString();
    std::string tag = data.value(Dap::KeysParam::TAG).toString();
    std::string sourceUrl = operationContext().nodeUrl;

    if(sourceUrl.empty())
        return getError("DapTxSharedHold requires parameter -sourceUrl");
    if(network.empty())
        return getError("DapTxSharedHold requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxSharedHold requires parameter -wallet address");
    if(ticker.empty())
        return getError("DapTxSharedHold requires parameter -token");
    if(value.empty())
        return getError("DapTxSharedHold requires parameter -value");
    if(fee.empty())
        return getError("DapTxSharedHold requires parameter -fee");
    if(signsMinimum.empty())
        return getError("DapTxSharedHold requires parameter -signs_minimum");
    if(pkeyHashes.empty())
        return getError("DapTxSharedHold requires parameter -pkey_hashes");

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
    const char* l_ticker_str = ticker.c_str();
    const char* l_value_str = value.c_str();
    const char* l_fee_str = fee.c_str();
    const char* l_signs_minimum_str = signsMinimum.c_str();
    const char* l_pkey_hashes_str = pkeyHashes.c_str();
    const char* l_tag_str = tag.empty() ? nullptr : tag.c_str();

    auto it = s_netMap.find(network);
    if(it == s_netMap.end())
        return getError("Unknown network: " + network);
    dap_chain_net_id_t l_net_id = {.uint64 = it->second.netId};
    const char* l_native_ticker = it->second.nativeTicker;

    dap_chain_addr_t* l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);
    const char* l_cert_path = nullptr;

    json_object* l_json_obj = dap_chain_tx_compose_wallet_shared_hold(l_net_id,
                                                                      l_net_name,
                                                                      l_native_ticker,
                                                                      l_url_str,
                                                                      l_port,
                                                                      l_cert_path,
                                                                      l_wallet_addr,
                                                                      l_ticker_str,
                                                                      l_value_str,
                                                                      l_fee_str,
                                                                      l_signs_minimum_str,
                                                                      l_pkey_hashes_str,
                                                                      l_tag_str);

    if(!l_json_obj)
    {
        return getError("Failed to create shared hold transaction");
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

REGISTER_COMMAND_WRITE(DapTxSharedHold, "transaction")
