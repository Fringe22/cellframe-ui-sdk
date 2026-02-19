#include "CreateCertificateDirectCommand.h"
#include "Helpers/CommandKeys.h"
#include "Helpers/DapPathDefines.h"
#include "../CertificateManager/DapCertificateType.h"

extern "C" {
#include "dap_common.h"
}

#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>
#include <sys/stat.h>
#include <filesystem>
#include "Factory/CommandRegistration.h"

#define LOG_TAG "CreateCertificateDirectCommand"

CreateCertificateDirectCommand::CreateCertificateDirectCommand(const std::string& name)
    : DapAbstractCertificateCommand(name)
{
    dapDebug() << "[CreateCertificateDirectCommand] Initialized with service name:" << name.c_str();
}

DapJsonValue CreateCertificateDirectCommand::executeCommand(const DapJsonObject& params)
{
    std::string errorMessage;
    if(!validateCreateParams(params, errorMessage))
    {
        dapWarning() << "[CreateCertificateDirectCommand] Parameter validation failed:" << errorMessage.c_str();
        DapJsonObject resultObj;
        resultObj.insert(RESULT_KEY, DapJsonValue(createErrorResult(errorMessage)));
        return DapJsonValue(resultObj);
    }

    std::string certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    std::string certSign = params.value(Dap::KeysParam::SIGN_CERT).toString();
    std::string path = params.value(Dap::KeysParam::PATH_CERT).toString();

    dapDebug() << "[CreateCertificateDirectCommand] Creating certificate:" << certName.c_str()
        << "with signature type:" << certSign.c_str() << "in directory:" << path.c_str();

    std::string status = statusOK();
    DapJsonObject data;
    std::string certPath = path + "/" + certName + ".dcert";
    bool exists = std::filesystem::exists(certPath);

    if(exists)
    {
        errorMessage = "Certificate is exists";
        status = statusFAIL();
        data.insert("fileName", DapJsonValue(certName));
    }
    else
    {
        dap_enc_key_type_t keyType = signTypeToKeyType(certSign);
        if(keyType == DAP_ENC_KEY_TYPE_INVALID)
        {
            errorMessage = "Unsupported signature type: " + certSign;
            status = statusFAIL();
            data.insert("fileName", DapJsonValue(certName));
        }
        else
        {
            std::string seed = params.value(Dap::KeysParam::SEED).toString();
            dap_cert_t* cert = nullptr;

            if(!seed.empty())
            {
                cert = createCertificateDirectWithSeed(certName, keyType, seed);
            }
            else
            {
                cert = createCertificateDirect(certName, keyType);
            }

            if(!cert)
            {
                errorMessage = "Failed to create certificate";
                status = statusFAIL();
                data.insert("fileName", DapJsonValue(certName));
            }
            else
            {
                dapDebug() << "[CreateCertificateDirectCommand] Certificate created in memory, adding metadata...";

                DapJsonObject metaDataObj;
                if(params.contains("metaData"))
                {
                    DapJsonValue metaVal = params.value("metaData");
                    if(metaVal.isObject())
                        metaDataObj = metaVal.toObject();
                }
                if(!metaDataObj.isEmpty())
                {
                    if(!addMetadataDirect(cert, metaDataObj))
                    {
                        dapWarning() << "[CreateCertificateDirectCommand] Failed to add metadata";
                    }
                }

                if(saveCertificateDirect(cert, certName, path))
                {
                    std::filesystem::path p(certPath);
                    data.insert("fileName", DapJsonValue(p.filename().string()));
                    data.insert("completeBaseName", DapJsonValue(p.stem().string()));
                    data.insert("filePath", DapJsonValue(std::filesystem::absolute(p).string()));
                    data.insert("dirType", DapJsonValue(DapCertificateType::DefaultDir));
                    data.insert("accessKeyType", DapJsonValue(DapCertificateType::PublicAndPrivate));

                    dapDebug() << "[CreateCertificateDirectCommand] Successfully created certificate:" << certName.c_str();
                }
                else
                {
                    errorMessage = "Certificate not created";
                    status = statusFAIL();
                    data.insert("fileName", DapJsonValue(certName));
                }
            }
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

    if(status == statusFAIL())
    {
        dapWarning() << "[CreateCertificateDirectCommand] Failed to create certificate:" << errorMessage.c_str();
    }

    return DapJsonValue(resultObj);
}

dap_cert_t* CreateCertificateDirectCommand::createCertificateDirect(const std::string& certName, dap_enc_key_type_t keyType)
{
    auto result = DapCertificateInterface::createCertificate(certName, keyType);

    if(!result.success)
    {
        dapWarning() << "[CreateCertificateDirectCommand] Failed to generate certificate:" << certName.c_str()
            << "Error:" << result.errorMessage.c_str();
        return nullptr;
    }

    dapDebug() << "[CreateCertificateDirectCommand] Successfully generated certificate in memory:" << certName.c_str();
    return result.certificate;
}

dap_cert_t* CreateCertificateDirectCommand::createCertificateDirectWithSeed(const std::string& certName, dap_enc_key_type_t keyType, const std::string& seed)
{
    auto result = DapCertificateInterface::createCertificateWithSeed(certName, keyType, seed);

    if(!result.success)
    {
        dapWarning() << "[CreateCertificateDirectCommand] Failed to generate certificate with seed:" << certName.c_str()
            << "Error:" << result.errorMessage.c_str();
        return nullptr;
    }

    dapDebug() << "[CreateCertificateDirectCommand] Successfully generated certificate with seed:" << certName.c_str();
    return result.certificate;
}

bool CreateCertificateDirectCommand::addMetadataDirect(dap_cert_t* cert, const DapJsonObject& metadata)
{
    if(!cert || metadata.isEmpty())
    {
        return true;
    }

    dapDebug() << "[CreateCertificateDirectCommand] Adding metadata items";

    DapCertificateInterface::MetadataMap stdMetadata = jsonObjectToMetadataMap(metadata);
    auto result = DapCertificateInterface::addMetadata(cert, stdMetadata);

    if(!result.success)
    {
        dapWarning() << "[CreateCertificateDirectCommand] Failed to add metadata:" << result.errorMessage.c_str();
        return false;
    }

    dapDebug() << "[CreateCertificateDirectCommand] Successfully added all metadata";
    return true;
}

bool CreateCertificateDirectCommand::saveCertificateDirect(dap_cert_t* cert, const std::string& certName, const std::string& certDir)
{
    if(!cert)
    {
        dapWarning() << "[CreateCertificateDirectCommand] Cannot save null certificate";
        return false;
    }

    if(certDir.empty())
    {
        dapWarning() << "[CreateCertificateDirectCommand] Certificate directory path is empty";
        return false;
    }

    auto result = DapCertificateInterface::saveCertificate(cert, certDir);

    if(!result.success)
    {
        dapWarning() << "[CreateCertificateDirectCommand] Failed to save certificate:" << certName.c_str()
            << "to directory:" << certDir.c_str() << "Error:" << result.errorMessage.c_str();
        return false;
    }

    dapDebug() << "[CreateCertificateDirectCommand] Successfully saved certificate:" << certName.c_str() << "to directory:" << certDir.c_str();
    return true;
}

dap_enc_key_type_t CreateCertificateDirectCommand::signTypeToKeyType(const std::string& signType)
{
    if(signType == "sig_dil")
        return DAP_ENC_KEY_TYPE_SIG_DILITHIUM;
    if(signType == "sig_falcon")
        return DAP_ENC_KEY_TYPE_SIG_FALCON;
    if(signType == "sig_sphincs")
        return DAP_ENC_KEY_TYPE_SIG_SPHINCSPLUS;

    dapWarning() << "[CreateCertificateDirectCommand] Unknown signature type:" << signType.c_str();
    return DAP_ENC_KEY_TYPE_INVALID;
}

DapCertificateInterface::MetadataMap CreateCertificateDirectCommand::jsonObjectToMetadataMap(const DapJsonObject& obj)
{
    DapCertificateInterface::MetadataMap stdMap;

    for(const auto& key : obj.keys())
    {
        stdMap[key] = jsonValueToMetadataValue(obj.value(key));
    }

    return stdMap;
}

DapCertificateInterface::MetadataValue CreateCertificateDirectCommand::jsonValueToMetadataValue(const DapJsonValue& val)
{
    if(val.isBool())
        return val.toBool();
    if(val.isDouble())
        return static_cast<int>(val.toDouble());
    if(val.isInt())
        return static_cast<int>(val.toInt64());

    return val.toString();
}

REGISTER_COMMAND_WRITE_NO_QUEUE(CreateCertificateDirectCommand, "certificate")
