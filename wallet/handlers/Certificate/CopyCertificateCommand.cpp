#include "CopyCertificateCommand.h"
#include "Helpers/CommandKeys.h"
#include "Helpers/DapPathDefines.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <filesystem>

#define LOG_TAG "CopyCertificateCommand"

CopyCertificateCommand::CopyCertificateCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
    dapDebug() << "[CopyCertificateCommand] Initialized with service name:" << name.c_str();
}

DapJsonValue CopyCertificateCommand::executeCommand(const DapJsonObject& params)
{
    DapAbstractCertificateCommand::executeCommand(params);
    std::string status = statusOK();
    std::string errorMessage;
    std::string certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    std::string newCertName = params.value(Dap::KeysParam::CERT_NAME_NEW).toString();
    std::string certPath = params.value(Dap::KeysParam::PATH_CERT).toString();

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(createErrorResult(errorMessage)));
        return DapJsonValue(resultObj);
    }

    dapDebug() << "[CopyCertificateCommand] Copying certificate:" << certName.c_str() << "from:" << certPath.c_str();

    std::string copyError;
    auto copyFile = [&](const std::string& sourceFilePath, const std::string& destinationDirPath) -> bool
    {
        std::filesystem::path destDir(destinationDirPath);
        if(!std::filesystem::exists(destDir))
        {
            dapDebug() << "[CopyCertificateCommand] Destination directory does not exist, creating:" << destinationDirPath.c_str();
            if(!std::filesystem::create_directories(destDir))
            {
                copyError = "Failed to create destination directory: " + destinationDirPath;
                return false;
            }
        }

        std::filesystem::path sourcePath(sourceFilePath);
        std::string destPath = destinationDirPath + "/" + sourcePath.filename().string();
        if(std::filesystem::exists(destPath))
        {
            copyError = "Certificate name already exists";
            dapDebug() << "[CopyCertificateCommand] The file already exists at destination:" << destPath;
            return false;
        }

        if(std::filesystem::exists(sourceFilePath))
        {
            try
            {
                std::filesystem::copy(sourceFilePath, destPath);
                dapDebug() << "[CopyCertificateCommand] Certificate copied.";
                return true;
            }
            catch(const std::exception& e)
            {
                copyError = "Certificate not copied.";
                return false;
            }
        }

        copyError = "File not found.";
        return false;
    };

    std::string destinationPath = params.value(Dap::KeysParam::PATH_CERT_DIST).toString();
    if(destinationPath.empty())
    {
        destinationPath = Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR;
    }

    if(copyFile(certPath, destinationPath))
    {
        status = statusOK();
    }
    else
    {
        status = statusFAIL();
        errorMessage = copyError.empty() ? "The certificate could not be copied" : copyError;
    }

    DapJsonObject result;
    result.insert("fileName", DapJsonValue(certName));

    DapJsonObject resultObj;
    if(status == statusOK())
    {
        resultObj = createSuccessResult(DapJsonValue(result));
    }
    else
    {
        resultObj = createErrorResult(errorMessage);
    }

    DapJsonObject resultWrapper;
    resultWrapper.insert(RESULT_KEY, DapJsonValue(resultObj));

    if(status == statusFAIL())
    {
        dapWarning() << "[CopyCertificateCommand] Failed to copy certificate:" << errorMessage.c_str();
    }

    return DapJsonValue(resultWrapper);
}

bool CopyCertificateCommand::validateCopyParams(const DapJsonObject& params, std::string& errorMessage)
{
    std::string certName = params.value("certName").toString();
    std::string certPath = params.value("certPath").toString();

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name for copy operation";
        return false;
    }

    if(certPath.empty())
    {
        errorMessage = "Destination path is required for copy operation";
        return false;
    }

    if(certPath.find("..") != std::string::npos)
    {
        errorMessage = "Invalid destination path - path traversal not allowed";
        return false;
    }

    return true;
}
