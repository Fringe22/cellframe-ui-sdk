#include "DapTxStakeDelegate.h"
#include "dap_chain_tx_compose.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxStakeDelegate"

DapTxStakeDelegate::DapTxStakeDelegate(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxStakeDelegate::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string cert = data.value(Dap::KeysParam::CERT_NAME).toString();
    std::string value = data.value(Dap::KeysParam::AMOUNT).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string sourceUrl = operationContext().nodeUrl;
    std::string nodeAddr = data.value(Dap::KeysParam::NODE_ADDR).toString();
    std::string pathCert = data.value(Dap::KeysParam::PATH_CERT).toString();

    if(!pathCert.empty())
    {
        cert = pathCert + "/" + cert;
    }

    if(sourceUrl.empty())
        return getError("DapTxStakeDelegate requires parameter -sourceUrl");
    if(network.empty())
        return getError("DapTxStakeDelegate requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxStakeDelegate requires parameter -wallet address");
    if(cert.empty())
        return getError("DapTxStakeDelegate requires parameter -cert");
    if(value.empty())
        return getError("DapTxStakeDelegate requires parameter -value");
    if(fee.empty())
        return getError("DapTxStakeDelegate requires parameter -fee");
    if(nodeAddr.empty())
        return getError("DapTxStakeDelegate requires parameter -nodeAddr");

    std::vector<std::string> urlList = getUrl(sourceUrl);
    if(urlList.size() == 1)
        return getError(urlList[0]);
    else if(urlList.empty())
        return getError("The node url is not specified.");

    uint16_t l_port = static_cast<uint16_t>(std::stoi(urlList[1]));
    std::string url = resolveIpFromName(urlList[0]);

    const char* l_net_str = network.c_str();
    const char* l_wallet_addr_str = walletAddr.c_str();
    const char* l_cert_str = cert.c_str();
    const char* l_pkey_full_str = nullptr;
    const char* l_value_str = value.c_str();
    const char* l_fee_str = fee.c_str();
    const char* l_node_addr_str = nodeAddr.c_str();
    const char* l_order_hash_str = nullptr;
    const char* l_url_str = url.c_str();
    const char* l_sovereign_addr_str = nullptr;

    auto it = s_netMap.find(network);
    if(it == s_netMap.end())
        return getError("Unknown network: " + network);
    dap_chain_net_id_t l_net_id = {.uint64 = it->second.netId};
    const char* l_native_ticker = it->second.nativeTicker;

    dap_chain_addr_t* l_wallet_addr = dap_chain_addr_from_str(l_wallet_addr_str);

    json_object* l_json_obj = dap_chain_tx_compose_srv_stake_delegate(l_net_id,
                                                                      l_net_str,
                                                                      l_native_ticker,
                                                                      l_url_str,
                                                                      l_port,
                                                                      NULL,
                                                                      l_wallet_addr,
                                                                      l_cert_str,
                                                                      l_pkey_full_str,
                                                                      l_value_str,
                                                                      l_node_addr_str,
                                                                      l_order_hash_str,
                                                                      l_sovereign_addr_str,
                                                                      l_fee_str);

    if(!l_json_obj)
    {
        return getError("Failed to create stake delegate transaction");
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

REGISTER_COMMAND_WRITE(DapTxStakeDelegate, "transaction")
