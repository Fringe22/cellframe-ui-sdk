#include "ExportPublicCertificateToFileDirectCommand.h"
#include "CellframeNodeConfig.h"
#include "CertificateManager/DapCertificateType.h"
#include "Factory/CommandRegistration.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <filesystem>

extern "C" {
#include "dap_cert.h"
#include "dap_cert_file.h"
#include "dap_common.h"
}

#define LOG_TAG "ExportPublicCertificateToFileDirectCommand"

namespace fs = std::filesystem;

ExportPublicCertificateToFileDirectCommand::ExportPublicCertificateToFileDirectCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
}

DapJsonValue ExportPublicCertificateToFileDirectCommand::executeCommand(const DapJsonObject& params)
{
    std::string status = statusOK();
    std::string errorMessage;

    std::string certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    std::string certPath = params.value(Dap::KeysParam::PATH_CERT).toString();
    std::string certDistPath = params.value(Dap::KeysParam::PATH_CERT_DIST).toString();

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        DapJsonObject failObj = createErrorResult(errorMessage);
        DapJsonObject wrapper;
        wrapper.insert(RESULT_KEY, DapJsonValue(failObj));
        return DapJsonValue(wrapper);
    }

    if(certPath.empty())
    {
        errorMessage = "Source certificate path is required";
        DapJsonObject failObj = createErrorResult(errorMessage);
        DapJsonObject wrapper;
        wrapper.insert(RESULT_KEY, DapJsonValue(failObj));
        return DapJsonValue(wrapper);
    }

    if(certDistPath.empty())
    {
        errorMessage = "Destination path is required";
        DapJsonObject failObj = createErrorResult(errorMessage);
        DapJsonObject wrapper;
        wrapper.insert(RESULT_KEY, DapJsonValue(failObj));
        return DapJsonValue(wrapper);
    }

    fs::path sourcePath(certPath);
    std::string originalCertName = sourcePath.stem().string();
    std::string newCertName = originalCertName + "_public";

    dapDebug() << "Exporting certificate:" << originalCertName
               << "as:" << newCertName
               << "from:" << certPath
               << "to directory:" << certDistPath;

    if(!fs::exists(sourcePath))
    {
        status = statusFAIL();
        errorMessage = "Source certificate file not found";

        DapJsonObject fileInfo;
        fileInfo.insert("fileName", DapJsonValue(sourcePath.filename().string()));
        fileInfo.insert("completeBaseName", DapJsonValue(sourcePath.stem().string()));
        fileInfo.insert("filePath", DapJsonValue(certPath));
        fileInfo.insert("dirType", DapJsonValue(static_cast<int>(DapCertificateType::DefaultDir)));
        fileInfo.insert("accessKeyType", DapJsonValue(static_cast<int>(DapCertificateType::Error)));

        DapJsonObject resultObj = createErrorResult(errorMessage);
        DapJsonObject resultWrapper;
        resultWrapper.insert(RESULT_KEY, DapJsonValue(resultObj));
        return DapJsonValue(resultWrapper);
    }

    std::string targetDirectory = certDistPath;
    fs::path targetDir(targetDirectory);

    if(!fs::exists(targetDir))
    {
        std::error_code ec;
        if(!fs::create_directories(targetDir, ec))
        {
            status = statusFAIL();
            errorMessage = "Failed to create target directory";
        }
    }

    std::string createdFilePath = (fs::path(targetDirectory) / (newCertName + ".dcert")).string();
    if(status == statusOK())
    {
        if(fs::exists(createdFilePath))
        {
            status = statusFAIL();
            errorMessage = "Target file already exists: " + createdFilePath;
        }
    }

    std::string exportResult;
    DapJsonObject result;

    if(status == statusOK())
    {
        exportResult = exportPublicCertificateToFileDirect(certPath, newCertName, targetDirectory);

        if(exportResult.empty())
        {
            fs::path newFilePath(createdFilePath);

            if(fs::exists(newFilePath))
            {
                result.insert("fileName", DapJsonValue(newFilePath.filename().string()));
                result.insert("completeBaseName", DapJsonValue(newFilePath.stem().string()));
                result.insert("filePath", DapJsonValue(fs::absolute(newFilePath).string()));
                result.insert("dirType", DapJsonValue(static_cast<int>(DapCertificateType::DefaultDir)));
                result.insert("accessKeyType", DapJsonValue(static_cast<int>(DapCertificateType::Public)));
            }
            else
            {
                status = statusFAIL();
                errorMessage = "Certificate was saved but file not found";
                result.insert("fileName", DapJsonValue(newCertName + ".dcert"));
            }

            dapDebug() << "Successfully exported certificate:" << originalCertName
                       << "as:" << newCertName << "to:" << createdFilePath;
        }
        else
        {
            status = statusFAIL();
            errorMessage = "Export failed: " + exportResult;
            result.insert("fileName", DapJsonValue(newCertName));
            dapWarning() << "Failed to export certificate:" << errorMessage;
        }
    }

    if(status != statusOK() && result.keys().empty())
    {
        result.insert("fileName", DapJsonValue(newCertName + ".dcert"));
        dapWarning() << "Failed to export certificate:" << errorMessage;
    }

    DapJsonObject resultObj;

    if(status == statusOK())
    {
        resultObj.insert(RESULT_KEY, DapJsonValue(createSuccessResult(DapJsonValue(result))));
    }
    else
    {
        resultObj.insert(ERROR_KEY, DapJsonValue(createErrorResult(errorMessage)));
    }

    return DapJsonValue(resultObj);
}

std::string ExportPublicCertificateToFileDirectCommand::exportPublicCertificateToFileDirect(
    const std::string& sourceCertPath,
    const std::string& newCertName,
    const std::string& targetDirectory)
{
    dapDebug() << "Starting direct export - source:" << sourceCertPath
               << "new:" << newCertName << "dir:" << targetDirectory;

    auto loadResult = DapCertificateInterface::loadCertificate(sourceCertPath);
    if(!loadResult.success)
    {
        return "Failed to load source certificate: " + loadResult.errorMessage;
    }

    dapDebug() << "Creating public certificate with name:" << newCertName;
    auto publicCertResult = DapCertificateInterface::createPublicCertificateFromCertificate(
        loadResult.certificate, newCertName);
    if(!publicCertResult.success)
    {
        if(loadResult.certificate)
        {
            dapDebug() << "Cleaning up source certificate (loaded from file)";
            dap_cert_delete(loadResult.certificate);
        }
        return "Failed to create public certificate: " + publicCertResult.errorMessage;
    }

    dapDebug() << "Saving public certificate to directory:" << targetDirectory;
    auto saveResult = DapCertificateInterface::saveCertificate(
        publicCertResult.certificate, targetDirectory);
    dapDebug() << "Save result success:" << saveResult.success;

    if(!saveResult.success)
    {
        if(loadResult.certificate)
        {
            dapDebug() << "Save failed, cleaning up source certificate";
            dap_cert_delete(loadResult.certificate);
        }
        return "Failed to save public certificate: " + saveResult.errorMessage;
    }

    if(loadResult.certificate)
    {
        dapDebug() << "Deleting source certificate (loaded from file)";
        dap_cert_delete(loadResult.certificate);
    }

    dapDebug() << "Successfully completed direct export";
    return {};
}

DapCertificateType::AccessKeyType ExportPublicCertificateToFileDirectCommand::getAccessKeyType(const std::string& certFilePath)
{
    DapCertificateInterface::AccessKeyType interfaceResult = DapCertificateInterface::getAccessKeyType(certFilePath);

    switch(interfaceResult)
    {
        case DapCertificateInterface::AccessKeyType::Public:
            return DapCertificateType::Public;
        case DapCertificateInterface::AccessKeyType::PublicAndPrivate:
            return DapCertificateType::PublicAndPrivate;
        case DapCertificateInterface::AccessKeyType::Error:
        default:
            return DapCertificateType::Error;
    }
}

REGISTER_COMMAND_WRITE_NO_QUEUE(ExportPublicCertificateToFileDirectCommand, "certificate")
