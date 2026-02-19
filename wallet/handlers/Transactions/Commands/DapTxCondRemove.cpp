#include "DapTxCondRemove.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

extern "C"
{
#include "dap_chain_tx_compose.h"
}

#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxCondRemove"

DapTxCondRemove::DapTxCondRemove(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxCondRemove::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string hashes = data.value(Dap::KeysParam::TX_HASH).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string srvUid = data.value(Dap::KeysParam::SRV_UID).toString();
    std::string sourceUrl = operationContext().nodeUrl;

    if(sourceUrl.empty())
        return getError("DapTxCondRemove requires parameter -sourceUrl");
    if(network.empty())
        return getError("DapTxCondRemove requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxCondRemove requires parameter -wallet address");
    if(hashes.empty())
        return getError("DapTxCondRemove requires parameter -hashes");
    if(fee.empty())
        return getError("DapTxCondRemove requires parameter -fee");
    if(srvUid.empty())
        return getError("DapTxCondRemove requires parameter -srv_uid");

    std::vector<std::string> urlList = getUrl(sourceUrl);
    if(urlList.size() == 1)
        return getError(urlList[0]);
    else if(urlList.empty())
        return getError("The node url is not specified.");

    return getError("Failed to create conditional transaction removal");
}

REGISTER_COMMAND_WRITE(DapTxCondRemove, "transaction")
