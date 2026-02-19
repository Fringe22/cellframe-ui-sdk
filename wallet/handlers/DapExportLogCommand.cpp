#include "DapExportLogCommand.h"
#include "Factory/CommandRegistration.h"

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapExportLogCommand"

#include <fstream>
#include <filesystem>
#include <array>

namespace fs = std::filesystem;

DapExportLogCommand::DapExportLogCommand(const std::string& asServicename)
    : DapAbstractCommand(asServicename)
{
}

DapJsonValue DapExportLogCommand::executeCommand(const DapJsonObject& params)
{
    std::string sourcePath;
    std::string targetPath;

    if(params.contains("params") && params.value("params").isArray())
    {
        DapJsonArray arr = params.value("params").toArray();
        if(arr.size() >= 2)
        {
            sourcePath = arr.at(0).toString();
            targetPath = arr.at(1).toString();
        }
    }
    else
    {
        sourcePath = params.value("sourcePath").toString();
        targetPath = params.value("targetPath").toString();
    }

    DapJsonObject resultObj;
    resultObj.insert(RESULT_KEY, DapJsonValue(false));

    if(sourcePath.empty() || targetPath.empty())
    {
        dapWarning() << "DapExportLogCommand: Invalid parameters - need sourcePath and targetPath";
        return DapJsonValue(resultObj);
    }

    fs::path source(sourcePath);
    fs::path target(targetPath);

    if(!fs::exists(source))
    {
        dapWarning() << "Source log file does not exist:" << sourcePath;
        return DapJsonValue(resultObj);
    }
    if(!fs::is_regular_file(source))
    {
        dapWarning() << "Source path is not a file:" << sourcePath;
        return DapJsonValue(resultObj);
    }

    fs::path targetDir = target.parent_path();
    if(!fs::exists(targetDir))
    {
        dapWarning() << "Target directory does not exist:" << targetDir.string();
        return DapJsonValue(resultObj);
    }

    std::ifstream sourceFile(source, std::ios::binary);
    if(!sourceFile)
    {
        dapWarning() << "Cannot open source file for reading:" << sourcePath;
        return DapJsonValue(resultObj);
    }

    std::ofstream targetFile(target, std::ios::binary);
    if(!targetFile)
    {
        dapWarning() << "Cannot open target file for writing:" << targetPath;
        return DapJsonValue(resultObj);
    }

    const size_t bufferSize = 8192;
    std::array<char, bufferSize> buffer;
    size_t totalBytes = 0;

    while(sourceFile.read(buffer.data(), bufferSize) || sourceFile.gcount() > 0)
    {
        std::streamsize bytesRead = sourceFile.gcount();
        if(bytesRead <= 0)
        {
            break;
        }

        targetFile.write(buffer.data(), bytesRead);
        if(!targetFile)
        {
            dapWarning() << "Error writing target file:" << targetPath;
            return DapJsonValue(resultObj);
        }
        totalBytes += static_cast<size_t>(bytesRead);

        if(sourceFile.eof())
        {
            break;
        }
    }

    sourceFile.close();
    targetFile.close();

    resultObj.insert(RESULT_KEY, DapJsonValue(true));
    return DapJsonValue(resultObj);
}

REGISTER_COMMAND_READ(DapExportLogCommand, "general")
