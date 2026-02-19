#include "DapMigrateWalletsCommand.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"
#include "CellframeNode.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <filesystem>

#define LOG_TAG "DapMigrateWalletsCommand"

DapMigrateWalletsCommand::DapMigrateWalletsCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapMigrateWalletsCommand::executeCommand(const DapJsonObject& params)
{
    std::string fromPathValue = params.value(Dap::KeysParam::PATH_WALLETS_FROM).toString();
    std::string toPathValue = params.value(Dap::KeysParam::PATH_WALLETS_TO).toString();

    std::string fromPath;
    std::string toPath;

    if(fromPathValue == Dap::CommonKeys::DEFAULT)
    {
        fromPath = cellframe_node::getCellframeNodeInterface(Dap::NodeMode::LOCAL_MODE)->getWalletPath();
    }
    else
    {
        fromPath = fromPathValue;
    }

    toPath = toPathValue;

    auto returnError = [](const std::string& error) -> DapJsonValue
    {
        DapJsonObject errObj;
        errObj.insert(Dap::JsonKeys::ERROR_KEY, DapJsonValue(error));
        return DapJsonValue(errObj);
    };

    if(fromPath.empty())
    {
        dapWarning() << "[" LOG_TAG "] The path to the source directory is not specified.";
        return returnError("The path to the source directory is not specified.");
    }
    if(toPath.empty())
    {
        dapWarning() << "[" LOG_TAG "] The path to the destination directory is not specified.";
        return returnError("The path to the destination directory is not specified.");
    }

    std::filesystem::path sourceDir(fromPath);
    std::filesystem::path destinationDir(toPath);

    if(!std::filesystem::exists(sourceDir) || !std::filesystem::is_directory(sourceDir))
    {
        std::string error = "The source wallet directory is missing or access rights are missing.: " + fromPath;
        dapWarning() << "[" LOG_TAG "] " << error;
        return returnError(error);
    }

    if(!std::filesystem::exists(destinationDir))
    {
        dapDebug() << "[" LOG_TAG "] Creating destination directory: " << toPath;
        if(!std::filesystem::create_directories(destinationDir))
        {
            std::string error = "Couldn't create a folder: " + toPath;
            dapWarning() << "[" LOG_TAG "] " << error;
            return returnError(error);
        }
    }

    for(const auto& entry : std::filesystem::directory_iterator(sourceDir))
    {
        if(entry.is_regular_file())
        {
            std::string ext = entry.path().extension().string();
            if(ext == ".dwallet" || ext == ".backup")
            {
                std::filesystem::path destFile = destinationDir / entry.path().filename();
                if(!std::filesystem::exists(destFile))
                {
                    try
                    {
                        std::filesystem::copy_file(entry.path(), destFile);
                        dapDebug() << "[" LOG_TAG "] Copying is successful:" << entry.path().filename().string();
                    }
                    catch(...)
                    {
                        dapWarning() << "[" LOG_TAG "] Couldn't copy the file:" << entry.path().filename().string();
                    }
                }
                else
                {
                    dapDebug() << "[" LOG_TAG "] The file already exists in the destination directory:" << entry.path().filename().string();
                }
            }
        }
    }

    DapJsonObject outputObj;
    outputObj.insert(RESULT_KEY, DapJsonValue(std::string("Success")));
    return DapJsonValue(outputObj);
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapMigrateWalletsCommand, "wallet")
