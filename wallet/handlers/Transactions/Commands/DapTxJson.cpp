#include "DapTxJson.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTxJson"

DapTxJson::DapTxJson(const std::string& name)
    : DapAbstractTransactionCommand(name)
{
}

std::string DapTxJson::preparationJson(const DapJsonObject& data, std::string& errorMessage)
{
    auto getError = [&errorMessage](const std::string& message) -> std::string
    {
        errorMessage = message;
        dapWarning() << "[" LOG_TAG "] " << errorMessage;
        return std::string();
    };

    if(!data.contains(Dap::KeysParam::JSON))
        return getError("The json parameter is not specified");
    std::string json = data.value(Dap::KeysParam::JSON).toString();
    return json;
}

REGISTER_COMMAND_WRITE(DapTxJson, "transaction")
