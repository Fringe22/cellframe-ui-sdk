#include "DapCreatePassForWallet.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/DapRequestTypes.h"
#include "RequestValidator/Wallet/DapConvertWalletRequest.h"
#include "DapWalletInterface.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapCreatePassForWallet"

DapCreatePassForWallet::DapCreatePassForWallet(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapCreatePassForWallet::executeCommand(const DapJsonObject& params)
{
    dapDebug() << "[" << name() << "] [executeCommand]";

    std::string walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    std::string path = params.value(Dap::KeysParam::WALLET_PATH).toString();
    std::string password = params.value(Dap::KeysParam::WALLET_PASSWORD).toString();
    bool isNodeWallet = params.value(Dap::KeysParam::IS_NODE_WALLET).toBool();

    bool isCreated = false;
    if(!isNodeWallet)
    {
        isCreated = DapWalletInterface::addPasswordWallet(path, walletName, password);
    }
    else
    {
        auto vRes = DapConvertWalletRequest(operationContext()).requestToNode(Dap::jsonObjectToParamMap(params));
        std::string resultStr = vRes.rawString();
        if(resultStr.find(SUCCESSFULL_MESSAGE) != std::string::npos)
        {
            isCreated = true;
        }
    }

    DapJsonObject resultObj;
    resultObj.insert(RESULT_KEY, DapJsonValue(isCreated ? std::string("Success") : std::string("Error, password is not created")));
    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapCreatePassForWallet, "wallet")
