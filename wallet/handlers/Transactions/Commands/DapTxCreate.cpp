#include "DapTxCreate.h"
#include "dap_common.h"
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <string>
#include <vector>
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxCreate"

static std::vector<std::string> variantToStringList(const DapJsonValue& variant)
{
    std::vector<std::string> result;
    if(variant.isArray())
    {
        DapJsonArray arr = variant.toArray();
        for(int i = 0; i < arr.size(); ++i)
        {
            result.push_back(arr.at(i).toString());
        }
    }
    return result;
}

DapTxCreate::DapTxCreate(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxCreate::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string addrTo = data.value(Dap::KeysParam::ADDR_TO).toString();
    std::vector<std::string> addressesTo = variantToStringList(data.value(Dap::KeysParam::ADDRESSES_TO));
    std::string amount = data.value(Dap::KeysParam::AMOUNT).toString();
    std::vector<std::string> amountList = variantToStringList(data.value(Dap::KeysParam::AMOUNT_LIST));
    std::string ticker = data.value(Dap::KeysParam::TOKEN_TICKER).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();

    std::string sourceUrl = operationContext().nodeUrl;

    if(sourceUrl.empty())
        return getError("DapTxCreate requires parameter -sourceUrl");
    if(network.empty())
        return getError("DapTxCreate requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxCreate requires parameter -wallet address");
    if(ticker.empty())
        return getError("DapTxCreate requires parameter -ticker");
    if(fee.empty())
        return getError("DapTxCreate requires parameter -fee");

    std::vector<std::string> urlList = getUrl(sourceUrl);
    if(urlList.size() == 1)
        return getError(urlList[0]);
    else if(urlList.empty())
        return getError("The node url is not specified.");

    uint16_t l_port = static_cast<uint16_t>(std::stoi(urlList[1]));
    std::string url = resolveIpFromName(urlList[0]);

    auto getStringTo = [](const std::string& str, const std::vector<std::string>& list) -> std::string
    {
        if(!str.empty()) return str;
        std::string result;
        int count = 0;
        for(const auto& item : list)
        {
            if(!item.empty())
            {
                if(count != 0) result += ',';
                result += item;
                count++;
            }
        }
        return result;
    };
    std::string addrListTo = getStringTo(addrTo, addressesTo);
    std::string valTo = getStringTo(amount, amountList);

    const char* addr_base58_to = addrListTo.c_str();
    const char* l_val = valTo.c_str();
    const char* l_wallet_addr_str = walletAddr.c_str();
    const char* l_token_ticker = ticker.c_str();
    const char* l_net_name = network.c_str();
    const char* l_url_str = url.c_str();
    const char* l_fee_str = fee.c_str();

    auto it = s_netMap.find(network);
    if(it == s_netMap.end())
        return getError("Unknown network: " + network);
    dap_chain_net_id_t l_net_id = {.uint64 = it->second.netId};
    const char* l_native_ticker = it->second.nativeTicker;

    dap_chain_addr_t* l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object* l_json_obj = dap_chain_tx_compose_tx_create(l_net_id,
                                                             l_net_name,
                                                             l_native_ticker,
                                                             l_url_str,
                                                             l_port,
                                                             NULL,
                                                             l_token_ticker,
                                                             l_val,
                                                             NULL,
                                                             l_fee_str,
                                                             addr_base58_to,
                                                             l_wallet_addr);
    if(!l_json_obj)
    {
        return getError("Failed to create transaction");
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

REGISTER_COMMAND_WRITE(DapTxCreate, "transaction")
