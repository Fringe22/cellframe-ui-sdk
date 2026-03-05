#include "CreateCertificateCommand.h"
#include "Helpers/CommandKeys.h"
#include "Helpers/DapPathDefines.h"
#include "../CertificateManager/DapCertificateType.h"
#ifdef __APPLE__
#include <TargetConditionals.h>
#endif
#include "dap_cert.h"
#include "dap_enc_key.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <sys/stat.h>

#define LOG_TAG "CreateCertificateCommand"

CreateCertificateCommand::CreateCertificateCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
    dapDebug() << "[CreateCertificateCommand] Initialized with service name:" << name.c_str();
}

DapJsonValue CreateCertificateCommand::executeCommand(const DapJsonObject& params)
{
    DapAbstractCertificateCommand::executeCommand(params);
    std::string errorMessage;
    if(!validateCreateParams(params, errorMessage))
    {
        dapWarning() << "[CreateCertificateCommand] Parameter validation failed:" << errorMessage.c_str();
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(createErrorResult(errorMessage)));
        return DapJsonValue(resultObj);
    }

    std::string certName = params.value("certName").toString();
    if(certName.empty())
        certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    std::string certSign = params.value("signCert").toString();
    if(certSign.empty())
        certSign = params.value(Dap::KeysParam::SIGN_CERT).toString();

    dapDebug() << "[CreateCertificateCommand] Creating certificate:" << certName.c_str() << "with signature type:" << certSign.c_str();

    std::string status = statusOK();
    DapJsonObject data;

    std::string defaultCaDir = Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR;
    std::string certPath = defaultCaDir + "/" + certName + ".dcert";

    struct stat st;
    bool exists = (stat(certPath.c_str(), &st) == 0);

    if(exists)
    {
        errorMessage = "Certificate is exists";
        status = statusFAIL();
        data.insert("fileName", DapJsonValue(certName));
    }
    else
    {
        std::string createCommand = "cert create " + certName + " " + certSign;
        std::string seed = params.value(Dap::KeysParam::SEED).toString();
        if(!seed.empty())
        {
            createCommand += " -seed " + seed;
        }

        dapInfo() << "[CreateCertificateCommand] command:" << createCommand.c_str();

        std::string result = requestToNode(createCommand);
        dapInfo() << "[CreateCertificateCommand] result:" << result.c_str();

        exists = (stat(certPath.c_str(), &st) == 0);
        if(exists)
        {
            DapJsonObject metaDataObj;
            if(params.contains("metaData"))
            {
                DapJsonValue metaVal = params.value("metaData");
                if(metaVal.isObject())
                    metaDataObj = metaVal.toObject();
            }
            if(!metaDataObj.isEmpty())
            {
                addMetaDataToCert(certName, metaDataObj);
            }

            size_t lastSlash = certPath.rfind('/');
            std::string fileName = (lastSlash != std::string::npos) ? certPath.substr(lastSlash + 1) : certPath;
            size_t dotPos = fileName.rfind('.');
            std::string completeBaseName = (dotPos != std::string::npos) ? fileName.substr(0, dotPos) : fileName;

            data.insert("fileName", DapJsonValue(fileName));
            data.insert("completeBaseName", DapJsonValue(completeBaseName));
            data.insert("filePath", DapJsonValue(certPath));
            data.insert("dirType", DapJsonValue(DapCertificateType::DefaultDir));
            data.insert("accessKeyType", DapJsonValue(DapCertificateType::PublicAndPrivate));

            dapDebug() << "[CreateCertificateCommand] Successfully created certificate:" << certName.c_str();
        }
        else
        {
            errorMessage = "Certificate not created";
            status = statusFAIL();
            data.insert("fileName", DapJsonValue(certName));
        }
    }

    DapJsonObject resultObj;
    if(status == statusOK())
    {
        resultObj.insert(RESULT_KEY, DapJsonValue(createSuccessResult(DapJsonValue(data))));
    }
    else
    {
        resultObj.insert(ERROR_KEY, DapJsonValue(createErrorResult(errorMessage)));
    }

    return DapJsonValue(resultObj);
}

bool CreateCertificateCommand::addMetaDataToCert(const std::string& certName, const DapJsonObject& metaData)
{
    dapDebug() << "[CreateCertificateCommand] Adding metadata to certificate:" << certName.c_str();

#if !(defined(__APPLE__) && TARGET_OS_IOS)
    for(const auto& key : metaData.keys())
    {
        std::string value = metaData.value(key).toString();
        std::string command = "cert add_metadata " + certName + " " + key + ":"
            + std::to_string(DAP_CERT_META_STRING) + ":" + std::to_string(value.size()) + ":" + value;

        dapDebug() << "[CreateCertificateCommand] Adding metadata command:" << command.c_str();

        std::string result = requestToNode(command);
        if(result.find("error") != std::string::npos || result.find("failed") != std::string::npos)
        {
            dapWarning() << "[CreateCertificateCommand] Failed to add metadata:" << key.c_str() << "=" << value.c_str();
            dapWarning() << "[CreateCertificateCommand] Node response:" << result.c_str();
        }
        else
        {
            dapDebug() << "[CreateCertificateCommand] Successfully added metadata:" << key.c_str() << "=" << value.c_str();
        }
    }
#endif

    return true;
}
