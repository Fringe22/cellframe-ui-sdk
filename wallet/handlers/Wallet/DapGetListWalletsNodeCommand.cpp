#include "DapGetListWalletsNodeCommand.h"
#include "Response/DapListWalletsResponse.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include <DapJsonCpp/DapJsonDocument.h>

DapGetListWalletsNodeCommand::DapGetListWalletsNodeCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapGetListWalletsNodeCommand::executeCommand(const DapJsonObject& params)
{
    auto walletEntries = DapListWalletsResponse().getListWallets(Dap::jsonObjectToParamMap(params));

    DapJsonArray walletsArray;
    for(const auto& entry : walletEntries)
    {
        DapJsonObject walletObj;
        walletObj.insert("name", DapJsonValue(entry.name));
        walletObj.insert("status", DapJsonValue(entry.status));
        walletObj.insert("signs", DapJsonValue(entry.signs));
        walletObj.insert("signDeprecated", DapJsonValue(entry.signDeprecated));
        walletsArray.append(DapJsonValue(walletObj));
    }

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, DapJsonValue(walletsArray));
    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapGetListWalletsNodeCommand, "wallet")
