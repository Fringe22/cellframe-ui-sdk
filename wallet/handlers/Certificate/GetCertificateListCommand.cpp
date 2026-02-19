#include "GetCertificateListCommand.h"
#include "CertificateManager/DapCertificateType.h"
#include "Helpers/CommandKeys.h"
#include "Helpers/DapPathDefines.h"
#include "dap_cert_file.h"
#include "DapCertificateInterface.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <filesystem>
#include "Factory/CommandRegistration.h"

#define LOG_TAG "GetCertificateListCommand"

GetCertificateListCommand::GetCertificateListCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
    dapDebug() << "[GetCertificateListCommand] Initialized with service name:" << name.c_str();
}

DapJsonValue GetCertificateListCommand::executeCommand(const DapJsonObject& params)
{
    std::string status = statusOK();
    std::string errorMessage;
    DapJsonArray result;

    std::string categoryFilter = params.value(Dap::KeysParam::CATEGORY_CERT).toString();
    dapDebug() << "[GetCertificateListCommand] categoryFilter:" << categoryFilter.c_str();

    auto parseDir = [&](const std::string& dirPath) -> bool
    {
        std::filesystem::path dir(dirPath);
        if(!std::filesystem::exists(dir) || !std::filesystem::is_directory(dir))
        {
            dapWarning() << "The directory does not exist:" << dirPath.c_str();
            return false;
        }

        for(const auto& entry : std::filesystem::directory_iterator(dir))
        {
            if(entry.path().extension() == ".dcert")
            {
                std::string fileName = entry.path().filename().string();
                std::string filePath = entry.path().string();
                std::string directory = entry.path().parent_path().string();

                DapJsonObject certInfo = getSimpleCertificateInfo(filePath, fileName, directory);

                bool shouldAddCertificate = true;
                if(!categoryFilter.empty())
                {
                    int accessType = certInfo.value(Dap::CertKeys::ACCESS_KEY_TYPE).toInt();
                    if(categoryFilter == "private")
                    {
                        shouldAddCertificate = (accessType == DapCertificateType::PublicAndPrivate);
                    }
                    else if(categoryFilter == "public")
                    {
                        shouldAddCertificate = (accessType == DapCertificateType::Public);
                    }
                }

                if(shouldAddCertificate)
                {
                    result.append(DapJsonValue(certInfo));
                }
            }
        }
        return true;
    };

    if(params.contains(Dap::KeysParam::CUSTOM_PATHS))
    {
        DapJsonValue pathsVal = params.value(Dap::KeysParam::CUSTOM_PATHS);
        if(pathsVal.isArray())
        {
            DapJsonArray pathsArr = pathsVal.toArray();
            dapDebug() << "[GetCertificateListCommand] Processing" << pathsArr.size() << "custom paths";
            for(int i = 0; i < pathsArr.size(); ++i)
            {
                std::string customPath = pathsArr.at(i).toString();
                if(!customPath.empty())
                {
                    dapDebug() << "[GetCertificateListCommand] Processing custom path:" << customPath.c_str();
                    parseDir(customPath);
                }
            }
        }
    }
    else
    {
        std::string privateCa = Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR.toStdString();
        std::string publicCa = Dap::UiSdkDefines::CellframeNode::SHARE_CA_DIR.toStdString();
        parseDir(privateCa);
        parseDir(publicCa);
        dapDebug() << "[GetCertificateListCommand]" << privateCa.c_str();
        dapDebug() << "[GetCertificateListCommand]" << publicCa.c_str();
    }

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
        dapWarning() << "[GetCertificateListCommand] Failed to get certificate list:" << errorMessage.c_str();
    }
    else
    {
        dapDebug() << "[GetCertificateListCommand] Successfully retrieved" << result.size() << "certificates";
    }

    return DapJsonValue(resultWrapper);
}

DapJsonObject GetCertificateListCommand::getSimpleCertificateInfo(const std::string& filePath, const std::string& fileName, const std::string& directory)
{
    DapJsonObject result;
    result.insert(Dap::CertKeys::FILE_NAME, DapJsonValue(fileName));
    size_t dotPos = fileName.rfind('.');
    std::string completeBaseName = (dotPos != std::string::npos) ? fileName.substr(0, dotPos) : fileName;
    result.insert(Dap::CertKeys::COMPLETE_BASE_NAME, DapJsonValue(completeBaseName));
    result.insert(Dap::CertKeys::FILE_PATH, DapJsonValue(filePath));
    result.insert(Dap::CertKeys::DIRECTORY, DapJsonValue(directory));
    result.insert(Dap::CertKeys::ACCESS_KEY_TYPE, DapJsonValue(getAccessKeyType(filePath)));
    return result;
}

DapCertificateType::AccessKeyType GetCertificateListCommand::convertAccessKeyType(DapCertificateInterface::AccessKeyType sdkType)
{
    switch(sdkType)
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

DapCertificateType::AccessKeyType GetCertificateListCommand::getAccessKeyType(const std::string& certFilePath)
{
    auto sdkResult = DapCertificateInterface::getAccessKeyType(certFilePath);
    return convertAccessKeyType(sdkResult);
}

REGISTER_COMMAND_READ(GetCertificateListCommand, "certificate")
