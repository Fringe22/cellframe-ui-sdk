#include "DapRemoveWalletCommand.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"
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
    bool isDeleted = false;
    DapJsonObject resultObj;

    if(params.contains("walletList"))
    {
        DapJsonObject walletsList = params.value("walletList").toObject();
        for(const auto& key : walletsList.keys())
        {
            std::string path = walletsList.value(key).toString();
            std::string wallet = key;

            std::filesystem::path dirPath(path);
            if(!std::filesystem::exists(dirPath) || !std::filesystem::is_directory(dirPath))
            {
                dapWarning() << "[" LOG_TAG "] Directory not found:" << path;
            }
            else
            {
                std::vector<std::filesystem::path> filesForRemove;
                filesForRemove.push_back(dirPath / (wallet + ".dwallet"));

                std::regex backupRegex("^" + wallet + "_\\d*\\.backup$");
                for(const auto& entry : std::filesystem::directory_iterator(dirPath))
                {
                    if(entry.is_regular_file())
                    {
                        std::string fileName = entry.path().filename().string();
                        if(std::regex_match(fileName, backupRegex))
                        {
                            filesForRemove.push_back(entry.path());
                        }
                    }
                }

                int success = 0;
                for(const auto& filePath : filesForRemove)
                {
                    if(std::filesystem::remove(filePath))
                    {
                        ++success;
                    }
                    else
                    {
                        dapWarning() << "[" LOG_TAG "] Error. Can't remove file " << filePath.string();
                    }
                }

                std::string resultStr = std::to_string(success) + "/" + std::to_string(static_cast<int>(filesForRemove.size()));
                resultObj.insert(MESSAGE, DapJsonValue(resultStr));

                if(success == static_cast<int>(filesForRemove.size()))
                {
                    isDeleted = true;
                }
            }
        }
    }

    resultObj.insert(SUCCESS, DapJsonValue(isDeleted));

    DapJsonObject outputObj;
    outputObj.insert(RESULT_KEY, DapJsonValue(resultObj));
    return DapJsonValue(outputObj);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapRemoveWalletCommand, "wallet")
