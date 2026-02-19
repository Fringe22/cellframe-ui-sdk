#include "DapTxDexPurchase.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxDexPurchase"

DapTxDexPurchase::DapTxDexPurchase(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxDexPurchase::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };
    return getError("Xchange purchase composer removed, use srv_dex commands");
}

REGISTER_COMMAND_WRITE(DapTxDexPurchase, "transaction")
