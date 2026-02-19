#include "DumpCertificateCommand.h"
#include "Helpers/CommandKeys.h"
#include "Helpers/DapPathDefines.h"
#include "dap_cert_file.h"
#include "dap_binary_tree.h"
#include "dap_strfuncs.h"
#include "DapCertificateInterface.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include "Factory/CommandRegistration.h"

#define LOG_TAG "DumpCertificateCommand"

DumpCertificateCommand::DumpCertificateCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
    dapDebug() << "[DumpCertificateCommand] Initialized with service name:" << name.c_str();
}

DapJsonValue DumpCertificateCommand::executeCommand(const DapJsonObject& params)
{
    std::string status = statusOK();
    std::string errorMessage;
    std::string certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    std::string certPath = params.value(Dap::KeysParam::PATH_CERT).toString();
    std::string categoryCert = params.value(Dap::KeysParam::CATEGORY_CERT).toString();

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(createErrorResult(errorMessage)));
        return DapJsonValue(resultObj);
    }

    std::string resolvedPath = resolveCertificatePath(certName, certPath, categoryCert);
    dapDebug() << "[DumpCertificateCommand] Dumping certificate:" << certName.c_str() << "from path:" << resolvedPath.c_str();

    DapJsonObject result;
    result.insert(Dap::CertKeys::FILE_PATH, DapJsonValue(resolvedPath));
    result.insert(Dap::CertKeys::DIRECTORY, params.value(Dap::KeysParam::DIRECTORY).toString());

    dap_cert_t* certFile = dap_cert_file_load(resolvedPath.c_str());

    if(certFile == nullptr)
    {
        status = statusFAIL();
        errorMessage = "Certificate does not exist";
        result.insert(Dap::CertKeys::NAME, DapJsonValue(certName));
    }
    else
    {
        auto publicKey = DapCertificateInterface::getPublicKeyHash(certFile);
        if(!publicKey.empty())
        {
            result.insert(Dap::CertKeys::PUBLIC_KEY, DapJsonValue(publicKey));
        }

        result.insert(Dap::CertKeys::NAME, DapJsonValue(std::string(certFile->name)));
        result.insert(Dap::CertKeys::SIGNATURE, DapJsonValue(std::string(dap_sign_type_to_str(dap_sign_type_from_key_type(certFile->enc_key->type)))));
        result.insert(Dap::CertKeys::PRIVATE_KEY_SIZE, DapJsonValue(static_cast<int64_t>(certFile->enc_key->priv_key_data_size)));
        result.insert(Dap::CertKeys::PUBLIC_KEY_SIZE, DapJsonValue(static_cast<int64_t>(certFile->enc_key->pub_key_data_size)));
        result.insert(Dap::CertKeys::META_SECTION_COUNT, DapJsonValue(static_cast<int64_t>(dap_binary_tree_count(certFile->metadata))));
        result.insert(Dap::CertKeys::SIGNATURE_CHAIN_SIZE, DapJsonValue(static_cast<int64_t>(dap_cert_count_cert_sign(certFile))));

        DapJsonArray metadata;
        auto metaMap = DapCertificateInterface::getMetadata(certFile);
        if(!metaMap.empty())
        {
            for(const auto& [key, value] : metaMap)
            {
                DapJsonObject metaObj;
                metaObj.insert(Dap::CertKeys::METADATA_KEY, DapJsonValue(key));
                metaObj.insert(Dap::CertKeys::METADATA_VALUE, DapJsonValue(value));
                metadata.append(DapJsonValue(metaObj));
            }
        }
        result.insert(Dap::CertKeys::METADATA, DapJsonValue(metadata));

        dap_cert_delete(certFile);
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
        dapWarning() << "[DumpCertificateCommand] Failed to dump certificate:" << errorMessage.c_str();
    }

    return DapJsonValue(resultObj);
}

std::string DumpCertificateCommand::resolveCertificatePath(const std::string& certName, const std::string& certPath, const std::string& categoryCert)
{
    std::string path;
    std::string defaultCaDir = Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR.toStdString();
    std::string shareCaDir = Dap::UiSdkDefines::CellframeNode::SHARE_CA_DIR.toStdString();

    if(!categoryCert.empty())
    {
        if(categoryCert == Dap::CategoryCert::PRIVATE)
        {
            path = defaultCaDir + "/" + certName + ".dcert";
        }
        else if(categoryCert == Dap::CategoryCert::USER_CERT)
        {
            path = certPath;
        }
        else
        {
            path = shareCaDir + "/" + certName + ".dcert";
        }
    }
    else
    {
        if(!certPath.empty())
        {
            path = certPath;
        }
        else
        {
            path = defaultCaDir + "/" + certName + ".dcert";
        }
    }

    return path;
}

REGISTER_COMMAND_READ(DumpCertificateCommand, "certificate")
