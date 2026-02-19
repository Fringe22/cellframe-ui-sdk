#include "ExportPublicCertificateToFileCommand.h"
#include "Helpers/CommandKeys.h"
#include "Helpers/DapPathDefines.h"
#include "CertificateManager/DapCertificateType.h"
#include "dap_cert_file.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <filesystem>
#include "Factory/CommandRegistration.h"

extern "C" {
#include "dap_cert.h"
}

#define LOG_TAG "ExportPublicCertificateToFileCommand"

ExportPublicCertificateToFileCommand::ExportPublicCertificateToFileCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
}

DapJsonValue ExportPublicCertificateToFileCommand::executeCommand(const DapJsonObject& params)
{
    std::string status = statusOK();
    std::string errorMessage;
    std::string certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    std::string certPath = params.value(Dap::KeysParam::PATH_CERT).toString();

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(createErrorResult(errorMessage)));
        return DapJsonValue(resultObj);
    }

    if(certPath.empty())
    {
        errorMessage = "Export file path is required";
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(createErrorResult(errorMessage)));
        return DapJsonValue(resultObj);
    }

    dapDebug() << "[ExportPublicCertificateToFileCommand] Exporting certificate:" << certName.c_str() << "to file:" << certPath.c_str();

    std::filesystem::path p(certPath);
    std::string newCertName = p.stem().string() + "_public";
    bool exists = std::filesystem::exists(certPath);

    DapJsonObject result;

    if(!exists)
    {
        status = statusFAIL();
        errorMessage = "Source certificate not found";
        result.insert("fileName", DapJsonValue(newCertName + ".dcert"));
        result.insert("completeBaseName", DapJsonValue(newCertName));
        result.insert("filePath", DapJsonValue(certPath));
        result.insert("dirType", DapJsonValue(DapCertificateType::DefaultDir));
        result.insert("accessKeyType", DapJsonValue(DapCertificateType::Error));
    }
    else
    {
        std::string command = "cert create_cert_pkey " + certName + " " + newCertName;
        std::string cmdResult = requestToNode(command);
        dapInfo() << "result:" << cmdResult.c_str();

        if(cmdResult.find("key has been created") == std::string::npos)
        {
            status = statusFAIL();
            errorMessage = "Failed to create public key";
            result.insert("fileName", DapJsonValue(newCertName + ".dcert"));
            result.insert("completeBaseName", DapJsonValue(newCertName));
            result.insert("filePath", DapJsonValue(certPath));
            result.insert("dirType", DapJsonValue(DapCertificateType::DefaultDir));
            result.insert("accessKeyType", DapJsonValue(DapCertificateType::Error));
        }
        else
        {
            std::string defaultCaDir = Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR.toStdString();
            std::string newFilePath = defaultCaDir + "/" + newCertName + ".dcert";
            result = getSimpleCertificateInfo(newFilePath, DapCertificateType::DefaultDir);
        }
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

    if(status == statusFAIL())
    {
        dapWarning() << "[ExportPublicCertificateToFileCommand] Failed to export certificate:" << errorMessage.c_str();
    }

    return DapJsonValue(resultObj);
}

DapJsonObject ExportPublicCertificateToFileCommand::getSimpleCertificateInfo(const std::string& filePath, DapCertificateType::DirType dirType)
{
    DapJsonObject result;
    std::filesystem::path p(filePath);
    result.insert("fileName", DapJsonValue(p.filename().string()));
    result.insert("completeBaseName", DapJsonValue(p.stem().string()));
    result.insert("filePath", DapJsonValue(std::filesystem::absolute(p).string()));
    result.insert("dirType", DapJsonValue(dirType));
    result.insert("accessKeyType", DapJsonValue(getAccessKeyType(filePath)));
    return result;
}

DapCertificateType::AccessKeyType ExportPublicCertificateToFileCommand::getAccessKeyType(const std::string& certFilePath)
{
    dap_cert_t* certFile = dap_cert_file_load(certFilePath.c_str());
    if(certFile == nullptr)
    {
        dapCritical() << "file not open" << certFilePath.c_str();
        return DapCertificateType::Error;
    }

    int privateKeySize = certFile->enc_key->priv_key_data_size;
    int publicKeySize = certFile->enc_key->pub_key_data_size;

    DapCertificateType::AccessKeyType res;
    if(privateKeySize == 0 && publicKeySize > 0)
        res = DapCertificateType::Public;
    else if(privateKeySize > 0 && publicKeySize > 0)
        res = DapCertificateType::PublicAndPrivate;
    else
    {
        dapWarning() << "Wrong Certificate! privateKeySize" << privateKeySize << "publicKeySize" << publicKeySize;
        res = DapCertificateType::Error;
    }

    dap_cert_delete(certFile);
    return res;
}

REGISTER_COMMAND_WRITE_NO_QUEUE(ExportPublicCertificateToFileCommand, "certificate")
