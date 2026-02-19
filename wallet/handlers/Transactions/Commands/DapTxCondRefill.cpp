#include "DapTxCondRefill.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

extern "C"
{
#include "dap_chain_tx_compose.h"
}

#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxCondRefill"

DapTxCondRefill::DapTxCondRefill(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxCondRefill::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    std::string walletAddr = data.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    std::string value = data.value(Dap::KeysParam::AMOUNT).toString();
    std::string fee = data.value(Dap::KeysParam::FEE).toString();
    std::string txCondHash = data.value(Dap::KeysParam::TX_HASH).toString();
    std::string sourceUrl = operationContext().nodeUrl;

    if(sourceUrl.empty())
        return getError("DapTxCondRefill requires parameter -sourceUrl");
    if(network.empty())
        return getError("DapTxCondRefill requires parameter -network");
    if(walletAddr.empty())
        return getError("DapTxCondRefill requires parameter -wallet address");
    if(value.empty())
        return getError("DapTxCondRefill requires parameter -value");
    if(fee.empty())
        return getError("DapTxCondRefill requires parameter -fee");
    if(txCondHash.empty())
        return getError("DapTxCondRefill requires parameter -tx");

    std::vector<std::string> urlList = getUrl(sourceUrl);
    if(urlList.size() == 1)
        return getError(urlList[0]);
    else if(urlList.empty())
        return getError("The node url is not specified.");

    (void)urlList;
    return getError("Failed to create conditional transaction refill");
}

REGISTER_COMMAND_WRITE(DapTxCondRefill, "transaction")
