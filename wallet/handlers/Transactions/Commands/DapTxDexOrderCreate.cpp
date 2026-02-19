#include "DapTxDexOrderCreate.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxDexOrderCreate"

DapTxDexOrderCreate::DapTxDexOrderCreate(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxDexOrderCreate::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };
    return getError("Xchange order create composer removed, use srv_dex commands");
}

REGISTER_COMMAND_WRITE(DapTxDexOrderCreate, "transaction")
