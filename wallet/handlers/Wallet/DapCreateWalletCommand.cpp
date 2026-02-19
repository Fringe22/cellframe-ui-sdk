#include "DapCreateWalletCommand.h"
#include "DapWalletInterface.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapCreateWalletCommand"

DapCreateWalletCommand::DapCreateWalletCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapCreateWalletCommand::executeCommand(const DapJsonObject& params)
{
    dapDebug() << "[" << name() << "] [executeCommand]";

    std::string walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    std::string sign = params.value(Dap::KeysParam::SIGN).toString();
    std::string hash = params.value(Dap::KeysParam::HASH).toString();
    std::string password = params.value(Dap::KeysParam::WALLET_PASSWORD).toString();
    std::string path = params.value(Dap::KeysParam::WALLET_PATH).toString();

    auto result = DapWalletInterface::createWallet(walletName, path, sign, hash, password);
    bool isSuccess = result.first;
    std::string message = result.second;

    DapJsonObject resultObj;
    if(isSuccess)
    {
        resultObj.insert(SUCCESS, DapJsonValue(true));
        resultObj.insert(MESSAGE, DapJsonValue(std::string("Wallet successfully created")));
        resultObj.insert(WALLET_NAME, DapJsonValue(walletName));
        dapDebug() << "[" LOG_TAG "] Wallet successfully created. wallet: " << walletName;
    }
    else
    {
        resultObj.insert(SUCCESS, DapJsonValue(false));
        resultObj.insert(MESSAGE, DapJsonValue(message));
        dapDebug() << "[" LOG_TAG "] The wallet was not created. wallet: " << walletName << " message " << message;
    }

    DapJsonObject outputObj;
    outputObj.insert(RESULT_KEY, DapJsonValue(resultObj));
    return DapJsonValue(outputObj);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapCreateWalletCommand, "wallet")
