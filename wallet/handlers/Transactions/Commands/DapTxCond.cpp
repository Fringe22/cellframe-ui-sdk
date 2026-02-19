#include "DapTxCond.h"
#include "dap_chain_tx_compose.h"
#include "dap_chain_datum_tx.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxCond"

DapTxCond::DapTxCond(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxCond::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string token = data.value(Dap::KeysParam::TOKEN_TICKER).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string value = data.value(Dap::KeysParam::AMOUNT).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string unit = data.value(Dap::KeysParam::UNIT).toString();
    std::string srv_uid = data.value(Dap::KeysParam::SRV_UID).toString();
    std::string pkeyHash = data.value(Dap::KeysParam::PKEY_HASH).toString();
    std::string cert = data.value(Dap::KeysParam::CERT_NAME).toString();

    std::string sourceUrl = operationContext().nodeUrl;

    if(sourceUrl.empty())
        return getError("DapTxCond requires parameter -sourceUrl");
    if(network.empty())
        return getError("DapTxCond requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxCond requires parameter -wallet address");
    if(token.empty())
        return getError("DapTxCond requires parameter -token");
    if(cert.empty() && pkeyHash.empty())
        return getError("DapTxCond requires parameter -cert or -pkeyHash");
    if(value.empty())
        return getError("DapTxCond requires parameter -value");
    if(fee.empty())
        return getError("DapTxCond requires parameter -fee");
    if(unit.empty())
        return getError("DapTxCond requires parameter -unit");
    if(srv_uid.empty())
        return getError("DapTxCond requires parameter -srv_uid");

    std::vector<std::string> urlList = getUrl(sourceUrl);
    if(urlList.size() == 1)
        return getError(urlList[0]);
    else if(urlList.empty())
        return getError("The node url is not specified.");

    uint16_t l_port = static_cast<uint16_t>(std::stoi(urlList[1]));
    std::string url = resolveIpFromName(urlList[0]);

    const char* l_token_ticker = token.c_str();
    const char* l_wallet_addr_str = walletAddr.c_str();
    const char* l_cert_str_path = nullptr;
    const char* l_cert_str = cert.empty() ? nullptr : cert.c_str();
    const char* l_pkey_hash_str = pkeyHash.empty() ? nullptr : pkeyHash.c_str();
    const char* l_value_datoshi_str = value.c_str();
    const char* l_value_fee_str = fee.c_str();
    const char* l_net_name = network.c_str();
    const char* l_unit_str = unit.c_str();
    const char* l_srv_uid_str = srv_uid.c_str();
    const char* l_url_str = url.c_str();

    auto it = s_netMap.find(network);
    if(it == s_netMap.end())
        return getError("Unknown network: " + network);
    dap_chain_net_id_t l_net_id = {.uint64 = it->second.netId};
    const char* l_native_ticker = it->second.nativeTicker;

    dap_chain_addr_t* l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    std::string valuePerUnitMaxStr = "50000000000000";
    const char* l_value_per_unit_max_str = valuePerUnitMaxStr.c_str();

    json_object* l_json_obj = dap_chain_tx_compose_tx_cond_create(l_net_id,
                                                                  l_net_name,
                                                                  l_native_ticker,
                                                                  l_url_str,
                                                                  l_port,
                                                                  l_cert_str_path,
                                                                  l_token_ticker,
                                                                  l_wallet_addr,
                                                                  l_cert_str,
                                                                  l_value_datoshi_str,
                                                                  l_value_fee_str,
                                                                  l_unit_str,
                                                                  l_value_per_unit_max_str,
                                                                  l_srv_uid_str,
                                                                  l_pkey_hash_str);

    if(!l_json_obj)
    {
        return getError("Failed to create conditional transaction");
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

REGISTER_COMMAND_WRITE(DapTxCond, "transaction")
