#include "DapMoveWalletCommand.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <filesystem>

#define LOG_TAG "DapMoveWalletCommand"

DapMoveWalletCommand::DapMoveWalletCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapMoveWalletCommand::executeCommand(const DapJsonObject& params)
{
    std::string currWalletAddr = params.value(Dap::KeysParam::PATH_WALLETS_FROM).toString();
    std::string walletAddr = params.value(Dap::KeysParam::PATH_WALLETS_TO).toString();

    auto moveFile = [](const std::string& sourceFilePath, const std::string& destinationDirPath) -> bool
    {
        std::filesystem::path sourcePath(sourceFilePath);
        std::filesystem::path destPath(destinationDirPath);
        std::filesystem::path destFile = destPath / sourcePath.filename();

        if(std::filesystem::exists(destFile))
        {
            dapDebug() << "[" LOG_TAG "] The file already exists.";
            return true;
        }

        if(std::filesystem::exists(sourcePath))
        {
            try
            {
                std::filesystem::copy_file(sourcePath, destFile);
                dapDebug() << "[" LOG_TAG "] Wallet copied.";
                return true;
            }
            catch(...)
            {
                dapDebug() << "[" LOG_TAG "] Wallet not copied.";
                return false;
            }
        }
        else
        {
            dapDebug() << "[" LOG_TAG "] File not found.";
            return false;
        }
    };

    DapJsonObject resulObject;
    DapJsonObject errorObject;

    if(currWalletAddr.find(walletAddr) == std::string::npos)
    {
        if(moveFile(currWalletAddr, walletAddr))
        {
            resulObject.insert("success", DapJsonValue(true));
        }
        else
        {
            resulObject.insert("success", DapJsonValue(false));
            dapDebug() << "[" LOG_TAG "] The wallet could not be transferred";
            errorObject.insert("code", DapJsonValue(0));
        }
    }
    else
    {
        dapDebug() << "[" LOG_TAG "] The wallet could not be transferred";
        errorObject.insert("code", DapJsonValue(1));
        resulObject.insert("success", DapJsonValue(false));
    }

    DapJsonObject result;
    if(!errorObject.isEmpty())
    {
        result.insert(ERROR_KEY, DapJsonValue(errorObject));
    }
    result.insert(RESULT_KEY, DapJsonValue(resulObject));
    return DapJsonValue(result);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapMoveWalletCommand, "wallet")
