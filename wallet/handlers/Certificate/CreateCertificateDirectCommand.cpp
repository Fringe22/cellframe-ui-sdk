#include "CreateCertificateDirectCommand.h"
#include "Helpers/CommandKeys.h"
#include "CellframeNodeConfig.h"
#include "../CertificateManager/DapCertificateType.h"

// Additional SDK headers
extern "C" {
#include "dap_common.h"
}

#include <QDebug>
#include <QFileInfo>
#include <QJsonDocument>
#include <QDateTime>

CreateCertificateDirectCommand::CreateCertificateDirectCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[CreateCertificateDirectCommand] Initialized with service name:" << asServiceName;
}

QVariant CreateCertificateDirectCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
    QString status = statusOK();
    QString errorMessage;
    
    if(!validateCreateParams(paramsMap, errorMessage))
    {
        qWarning() << "[CreateCertificateDirectCommand] Parameter validation failed:" << errorMessage;
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }
    
    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString certSign = paramsMap.value(Dap::KeysParam::SIGN_CERT).toString();
    QString path = paramsMap.value(Dap::KeysParam::PATH_CERT).toString();

    qDebug() << "[CreateCertificateDirectCommand] Creating certificate:" << certName 
             << "with signature type:" << certSign << "in directory:" << path;
    
    QJsonObject data;
    QString certPath = path + QDir::separator() + certName + ".dcert";
    QFileInfo info(certPath);

    if(info.exists())
    {
        errorMessage = QString("Certificate is exists");
        status = statusFAIL();
        data.insert("fileName", certName);
    }
    else
    {
        dap_enc_key_type_t keyType = signTypeToKeyType(certSign);
        if(keyType == DAP_ENC_KEY_TYPE_INVALID)
        {
            errorMessage = QString("Unsupported signature type: %1").arg(certSign);
            status = statusFAIL();
            data.insert("fileName", certName);
        }
        else
        {
            dap_cert_t *cert = createCertificateDirect(certName, keyType);
            if(!cert)
            {
                errorMessage = QString("Failed to create certificate");
                status = statusFAIL();
                data.insert("fileName", certName);
            }
            else
            {
                qDebug() << "[CreateCertificateDirectCommand] Certificate created in memory, adding metadata...";
                
                QVariantMap metaData = prepareMetadata(paramsMap);
                if(!metaData.isEmpty())
                {
                    if(!addMetadataDirect(cert, metaData))
                    {
                        qWarning() << "[CreateCertificateDirectCommand] Failed to add metadata";
                    }
                }
                               
                if(saveCertificateDirect(cert, certName, path))
                {
                    info.refresh();

                    data.insert("fileName", info.fileName());
                    data.insert("completeBaseName", info.completeBaseName());
                    data.insert("filePath", info.filePath());
                    data.insert("dirType", DapCertificateType::DefaultDir);
                    data.insert("accessKeyType", DapCertificateType::PublicAndPrivate);
                    
                    qDebug() << "[CreateCertificateDirectCommand] Successfully created certificate:" << certName;
                }
                else
                {
                    errorMessage = QString("Certificate not created");
                    status = statusFAIL();
                    data.insert("fileName", certName);
                    
                    // Cleanup on failure
                    cleanupCertificate(cert);
                }
            }
        }
    }
    QJsonObject resultObj;
    
    if(isWeb3)
    {
        if(status == statusOK())
        {
            resultObj = createWeb3Result(data, paramsMap);
        }
        else
        {
            resultObj = createErrorResult(errorMessage);
        }
    }
    else
    {
        if(status == statusOK())
        {
            resultObj = createSuccessResult(data);
        }
        else
        {
            resultObj = createErrorResult(errorMessage);
        }

        QJsonObject resultWrapper;
        resultWrapper.insert(RESULT_KEY, resultObj);
        resultObj = resultWrapper;
    }
    
    if(status == statusFAIL())
    {
        qWarning() << "[CreateCertificateDirectCommand] Failed to create certificate:" << errorMessage;
    }
    else
    {
        qDebug() << "[CreateCertificateDirectCommand] Successfully processed certificate creation for:" << certName;
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

bool CreateCertificateDirectCommand::validateCreateParams(const QVariantMap &params, QString &errorMessage)
{
    QString certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    QString certSign = params.value(Dap::KeysParam::SIGN_CERT).toString();

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name. Name cannot be empty or contain '..'";
        return false;
    }

    if(certSign.isEmpty())
    {
        errorMessage = "Signature type is required for certificate creation";
        return false;
    }

    QStringList supportedSignatures = {
        "sig_dil",
        "sig_falcon"
    };

    if(!supportedSignatures.contains(certSign))
    {
        errorMessage = QString("Unsupported signature type: %1. Supported types: %2")
                      .arg(certSign, supportedSignatures.join(", "));
        return false;
    }

    qDebug() << "[CreateCertificateDirectCommand] Parameters validated successfully";
    return true;
}

dap_cert_t* CreateCertificateDirectCommand::createCertificateDirect(const QString &certName, dap_enc_key_type_t keyType)
{
    std::string stdCertName = certName.toStdString();
    
    if(keyType == DAP_ENC_KEY_TYPE_INVALID)
    {
        qWarning() << "[CreateCertificateDirectCommand] Invalid key type:" << keyType;
        return nullptr;
    }

    auto result = DapCertificateInterface::createCertificate(stdCertName, keyType);
    
    if(!result.success)
    {
        qWarning() << "[CreateCertificateDirectCommand] Failed to generate certificate:" << certName 
                   << "Error:" << QString::fromStdString(result.errorMessage);
        return nullptr;
    }
    
    qDebug() << "[CreateCertificateDirectCommand] Successfully generated certificate in memory:" << certName;
    return result.certificate;
}

bool CreateCertificateDirectCommand::addMetadataDirect(dap_cert_t *cert, const QVariantMap &metadata)
{
    if(!cert || metadata.isEmpty())
    {
        return true;
    }
    
    qDebug() << "[CreateCertificateDirectCommand] Adding" << metadata.size() << "metadata items";

    DapCertificateInterface::MetadataMap stdMetadata = qtMapToStdMap(metadata);

    auto result = DapCertificateInterface::addMetadata(cert, stdMetadata);
    
    if(!result.success)
    {
        qWarning() << "[CreateCertificateDirectCommand] Failed to add metadata:" 
                   << QString::fromStdString(result.errorMessage);
        return false;
    }
    
    qDebug() << "[CreateCertificateDirectCommand] Successfully added all metadata";
    return true;
}

QVariantMap CreateCertificateDirectCommand::prepareMetadata(const QVariantMap &params)
{
    QVariantMap metaData = params;

    QStringList systemParams = {
        Dap::KeysParam::WEB3,
        Dap::KeysParam::CERT_NAME,
        Dap::KeysParam::PATH_CERT,
        Dap::KeysParam::SIGN_CERT,
        Dap::KeysParam::CATEGORY_CERT,
        Dap::KeysParam::NODE_URL,
        Dap::KeysParam::WEB3_METHOD,
        "certName",
        "newCertName",
        "certPath",
        "certSign",
        "categoryCert",
        "network"
    };

    for (const QString &param : systemParams)
    {
        if(metaData.contains(param))
        {
            metaData.remove(param);
        }
    }

    qDebug() << "[CreateCertificateDirectCommand] Prepared metadata with" << metaData.size() << "parameters";
    return metaData;
}

bool CreateCertificateDirectCommand::saveCertificateDirect(dap_cert_t *cert, const QString &certName, const QString &certDir)
{
    if(!cert)
    {
        qWarning() << "[CreateCertificateDirectCommand] Cannot save null certificate";
        return false;
    }

    if(certDir.isEmpty())
    {
        qWarning() << "[CreateCertificateDirectCommand] Certificate directory path is empty";
        return false;
    }

    std::string stdCertDir = certDir.toStdString();

    auto result = DapCertificateInterface::saveCertificate(cert, stdCertDir);
    
    if(!result.success)
    {
        qWarning() << "[CreateCertificateDirectCommand] Failed to save certificate:" << certName
                   << "to directory:" << certDir << "Error:" << QString::fromStdString(result.errorMessage);
        return false;
    }
    
    qDebug() << "[CreateCertificateDirectCommand] Successfully saved certificate:" << certName 
             << "to directory:" << certDir;
    return true;
}

dap_enc_key_type_t CreateCertificateDirectCommand::signTypeToKeyType(const QString &signType)
{
    if(signType == "sig_dil")
    {
        return DAP_ENC_KEY_TYPE_SIG_DILITHIUM;
    }
    else if(signType == "sig_falcon")
    {
        return DAP_ENC_KEY_TYPE_SIG_FALCON;
    }
    else
    {
        qWarning() << "[CreateCertificateDirectCommand] Unknown signature type:" << signType;
        return DAP_ENC_KEY_TYPE_INVALID;
    }
}

void CreateCertificateDirectCommand::cleanupCertificate(dap_cert_t *cert)
{
    // Note: For certificates created in memory (not loaded from files),
    // cleanup is typically handled by the SDK automatically.
    // No explicit cleanup needed here.
    Q_UNUSED(cert)
    qDebug() << "[CreateCertificateDirectCommand] Certificate cleanup not needed for memory-created certificates";
}

DapCertificateInterface::MetadataMap CreateCertificateDirectCommand::qtMapToStdMap(const QVariantMap &qtMap)
{
    DapCertificateInterface::MetadataMap stdMap;
    
    for (auto it = qtMap.constBegin(); it != qtMap.constEnd(); ++it)
    {
        std::string key = it.key().toStdString();
        DapCertificateInterface::MetadataValue value = qtVariantToStdVariant(it.value());
        stdMap[key] = value;
    }
    
    return stdMap;
}

DapCertificateInterface::MetadataValue CreateCertificateDirectCommand::qtVariantToStdVariant(const QVariant &qtValue)
{
    switch (qtValue.typeId())
    {
        case QMetaType::QString:
            return std::string(qtValue.toString().toStdString());
        
        case QMetaType::Bool:
            return qtValue.toBool();
        
        case QMetaType::Int:
        case QMetaType::UInt:
        case QMetaType::LongLong:
        case QMetaType::ULongLong:
            return qtValue.toInt();
        
        case QMetaType::QDateTime:
            return static_cast<std::time_t>(qtValue.toDateTime().toSecsSinceEpoch());
        
        case QMetaType::QByteArray:
        {
            QByteArray byteArray = qtValue.toByteArray();
            std::vector<uint8_t> stdVector(byteArray.begin(), byteArray.end());
            return stdVector;
        }
        
        default:
            return std::string(qtValue.toString().toStdString());
    }
} 
