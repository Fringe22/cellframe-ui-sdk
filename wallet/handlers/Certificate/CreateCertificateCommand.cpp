#include "CreateCertificateCommand.h"
#include "Helpers/CommandKeys.h"
#include "CellframeNodeConfig.h"
#include "../CertificateManager/DapCertificateType.h"
#include "dap_cert.h"
#include "dap_enc_key.h"

#include <QDebug>
#include <QFileInfo>
#include <QJsonDocument>
#include <QMap>

CreateCertificateCommand::CreateCertificateCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[CreateCertificateCommand] Initialized with service name:" << asServiceName;
}

QVariant CreateCertificateCommand::respondToClient(const QVariant &args)
{
    // Call parent implementation
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
    // Validate input parameters
    QString errorMessage;
    if (!validateCreateParams(paramsMap, errorMessage))
    {
        qWarning() << "[CreateCertificateCommand] Parameter validation failed:" << errorMessage;
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }

    QString certName = paramsMap.value("certName").toString();
    QString certSign = paramsMap.value("signCert").toString();

    qDebug() << "[CreateCertificateCommand] Creating certificate:" << certName << "with signature type:" << certSign;

    // Execute command - create certificate (simplified like original)
    QString status = statusOK();
    QJsonObject data;
    
    // Prepare metadata by filtering out system parameters
    QVariantMap metaData = prepareMetadata(paramsMap);

    // Check if certificate already exists
    QString certPath = QString("%1/%2.dcert").arg(CellframeNodeConfig::instance()->getDefaultCADir(), certName);
    QFileInfo info(certPath);
    
    if (info.exists())
    {
        errorMessage = QString("Certificate is exists");
        status = statusFAIL();
        data.insert("fileName", certName);
    }
    else
    {
        // Create certificate using simple node command (like original)
        QString createCommand = QString("cert create %1 %2").arg(certName, certSign);
        qInfo() << "[CreateCertificateCommand] command:" << createCommand;
        
        QString result = requestToNode(createCommand);
        qInfo() << "[CreateCertificateCommand] result:" << result.simplified();
        
        // Refresh file info to check if certificate was created
        info.refresh();
        
        if (info.exists()) 
        {
            // Certificate created successfully
            qDebug() << "[CreateCertificateCommand] add cert metaData" << metaData.size();
            
            // Add metadata if provided  
            if (!metaData.isEmpty())
            {
                addMetaDataToCert(certName, metaData);
                // TODO: check error add metadata
            }
            
            // Return successful result with file info (like original)
            data.insert("fileName", info.fileName());
            data.insert("completeBaseName", info.completeBaseName());
            data.insert("filePath", info.filePath());
            data.insert("dirType", DapCertificateType::DefaultDir);
            data.insert("accessKeyType", DapCertificateType::PublicAndPrivate);
            
            qDebug() << "[CreateCertificateCommand] Successfully created certificate:" << certName;
        } 
        else 
        {
            // Certificate creation failed
            errorMessage = QString("Certificate not created");
            status = statusFAIL();
            data.insert("fileName", certName);
        }
    }
    
    // Build response
    QJsonObject resultObj;
    
    if (isWeb3)
    {
        // Web3 response format
        if (status == statusOK())
        {
            resultObj = createWeb3Result(data, paramsMap);
        }
        else
        {
            resultObj = createErrorResult(errorMessage);
            addWeb3Result(resultObj, paramsMap);
        }
    }
    else
    {
        // Standard response format
        if (status == statusOK())
        {
            resultObj = createSuccessResult(data);
        }
        else
        {
            resultObj = createErrorResult(errorMessage);
        }
        
        // Wrap in result object
        QJsonObject resultWrapper;
        resultWrapper.insert(RESULT_KEY, resultObj);
        resultObj = resultWrapper;
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

QVariantMap CreateCertificateCommand::prepareMetadata(const QVariantMap &params)
{
    QVariantMap metaData = params;

    // Remove system parameters that are not metadata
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
        if (metaData.contains(param))
        {
            metaData.remove(param);
        }
    }

    qDebug() << "[CreateCertificateCommand] Prepared metadata with" << metaData.size() << "parameters";

    return metaData;
}

bool CreateCertificateCommand::validateCreateParams(const QVariantMap &params, QString &errorMessage)
{
    QString certName = params.value("certName").toString();
    QString certSign = params.value("signCert").toString();

    // Validate certificate name
    if (!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name. Name cannot be empty or contain '..'";
        return false;
    }

    // Validate signature type
    if (certSign.isEmpty())
    {
        errorMessage = "Signature type is required for certificate creation";
        return false;
    }

    // Check if signature type is supported
    QStringList supportedSignatures = {
                                       "sig_dil",
                                       "sig_falcon"
    };

    if (!supportedSignatures.contains(certSign))
    {
        errorMessage = QString("Unsupported signature type: %1. Supported types: %2")
                      .arg(certSign, supportedSignatures.join(", "));
        return false;
    }

    qDebug() << "[CreateCertificateCommand] Parameters validated successfully";
    return true;
}

bool CreateCertificateCommand::addMetaDataToCert(const QString &certName, const QVariantMap& metaData)
{
    qDebug() << "[CreateCertificateCommand] Adding metadata to certificate:" << certName;
    
#ifndef Q_OS_IOS
    auto iterator = metaData.constBegin();
    while (iterator != metaData.constEnd()) {
        QString value = iterator.value().toString();
        
        QString command = QString("cert add_metadata %1 %2")
                                   .arg(certName).arg(QString("%1:%2:%3:%4")    //  key:type:length:value
                                                                          .arg(iterator.key())
                                                                          .arg(DAP_CERT_META_STRING)
                                                                          .arg(value.size())
                                                                          .arg(value)
                                                                       );

        qDebug() << "[CreateCertificateCommand] Adding metadata command:" << command;
        
        QString result = requestToNode(command);
        
        if (result.contains("error") || result.contains("failed"))
        {
            qWarning() << "[CreateCertificateCommand] Failed to add metadata:" << iterator.key() << "=" << value;
            qWarning() << "[CreateCertificateCommand] Node response:" << result;
        }
        else
        {
            qDebug() << "[CreateCertificateCommand] Successfully added metadata:" << iterator.key() << "=" << value;
        }
        
        ++iterator;
    }
#endif

    return true;
}
