#include "DapRemoveWalletCommand.h"
#include "Helpers/CommandKeys.h"
#include "DapWalletInterface.h"
#include <DapLogCpp/DapLog.h>
#include <filesystem>
#include <regex>

#define LOG_TAG "DapRemoveWalletCommand"

DapRemoveWalletCommand::DapRemoveWalletCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapRemoveWalletCommand::executeCommand(const DapJsonObject& params)
{
    DapAbstractCommand::executeCommand(params);
    bool isDeleted = false;
    DapJsonObject resultObj;

    if(params.contains("walletList"))
    {
        DapJsonObject walletsList = params.value("walletList").toObject();
        int totalWallets = static_cast<int>(walletsList.keys().size());
        int successCount = 0;

        for(const auto& key : walletsList.keys())
        {
            std::string path = walletsList.value(key).toString();
            std::string wallet = key;

            // Use DapWalletInterface::deleteWallet which closes wallet via SDK before deletion
            QString qPath = QString::fromStdString(path);
            QString qWallet = QString::fromStdString(wallet);
            
            if(DapWalletInterface::deleteWallet(qPath, qWallet))
            {
                ++successCount;
                
                // Also remove backup files
                std::filesystem::path dirPath(path);
                if(std::filesystem::exists(dirPath) && std::filesystem::is_directory(dirPath))
                {
                    std::regex backupRegex("^" + wallet + "_\\d*\\.backup$");
                    for(const auto& entry : std::filesystem::directory_iterator(dirPath))
                    {
                        if(entry.is_regular_file())
                        {
                            std::string fileName = entry.path().filename().string();
                            if(std::regex_match(fileName, backupRegex))
                            {
                                if(!std::filesystem::remove(entry.path()))
                                {
                                    dapWarning() << "[" LOG_TAG "] Error. Can't remove backup file " << entry.path().string();
                                }
                            }
                        }
                    }
                }
            }
            else
            {
                dapWarning() << "[" LOG_TAG "] Failed to delete wallet:" << wallet << "at path:" << path;
            }
        }

        std::string resultStr = std::to_string(successCount) + "/" + std::to_string(totalWallets);
        resultObj.insert(MESSAGE, DapJsonValue(resultStr));

        isDeleted = (successCount == totalWallets);
    }

    resultObj.insert(SUCCESS, DapJsonValue(isDeleted));

    DapJsonObject outputObj;
    outputObj.insert(RESULT_KEY, DapJsonValue(resultObj));
    return DapJsonValue(outputObj);
}
