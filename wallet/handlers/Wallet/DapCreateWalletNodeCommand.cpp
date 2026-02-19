#include "DapCreateWalletNodeCommand.h"
#include "Helpers/DapRequestTypes.h"
#include "RequestValidator/Wallet/DapAddWalletRequest.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapCreateWalletNodeCommand"

DapCreateWalletNodeCommand::DapCreateWalletNodeCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapCreateWalletNodeCommand::executeCommand(const DapJsonObject& params)
{
    dapDebug() << "[" << name() << "] [executeCommand]";

    std::string walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();

    auto result = DapAddWalletRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
    DapJsonDocument requestDoc = DapJsonDocument::fromJson(result.rawString());
    DapJsonObject txObject = requestDoc.object();

    auto getError = [this, &walletName](const std::string& message) -> DapJsonValue
    {
        dapWarning() << "[" LOG_TAG "] " << message;
        DapJsonObject resultObj;
        resultObj.insert(SUCCESS, DapJsonValue(false));
        resultObj.insert(MESSAGE, DapJsonValue(message));
        DapJsonObject outputObj;
        outputObj.insert(RESULT_KEY, DapJsonValue(resultObj));
        return DapJsonValue(outputObj);
    };

    if(!txObject.contains("result"))
    {
        return getError("The result item was not found.");
    }
    DapJsonArray level1 = txObject.value("result").toArray();
    if(level1.isEmpty())
    {
        return getError("the first result attachment has been changed.");
    }

    DapJsonArray level2 = level1.at(0).toArray();
    if(level2.isEmpty())
    {
        return getError("the second result attachment has been changed.");
    }
    if(!level2.at(0).isObject())
    {
        return getError("the second result level has been changed.");
    }

    DapJsonObject resulObject = level2.at(0).toObject();
    if(!resulObject.contains("status"))
    {
        return getError("Status not found.");
    }

    std::string status = resulObject.value("status").toString();
    DapJsonObject resultObj;
    if(status.find("successfully created") != std::string::npos || status.find("success") != std::string::npos)
    {
        resultObj.insert(SUCCESS, DapJsonValue(true));
        resultObj.insert(MESSAGE, DapJsonValue(std::string("Wallet successfully created")));
        resultObj.insert(WALLET_NAME, DapJsonValue(walletName));
        dapDebug() << "[" LOG_TAG "] Wallet successfully created. wallet: " << walletName;
    }
    else
    {
        resultObj.insert(SUCCESS, DapJsonValue(false));
        resultObj.insert(MESSAGE, DapJsonValue(std::string("Something went wrong.")));
        dapDebug() << "[" LOG_TAG "] The wallet was not created. wallet: " << walletName;
    }

    DapJsonObject outputObj;
    outputObj.insert(RESULT_KEY, DapJsonValue(resultObj));
    return DapJsonValue(outputObj);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapCreateWalletNodeCommand, "wallet")
