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
    
    QString errorMessage;
    if(!validateCreateParams(paramsMap, errorMessage))
    {
        qWarning() << "[CreateCertificateCommand] Parameter validation failed:" << errorMessage;
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }

    QString certName = paramsMap.value("certName").toString();
    QString certSign = paramsMap.value("signCert").toString();

    qDebug() << "[CreateCertificateCommand] Creating certificate:" << certName << "with signature type:" << certSign;

    QString status = statusOK();
    QJsonObject data;
    
    QVariantMap metaData = prepareMetadata(paramsMap);

    QString certPath = QString("%1/%2.dcert").arg(CellframeNodeConfig::instance()->getDefaultCADir(), certName);
    QFileInfo info(certPath);
    
    if(info.exists())
    {
        errorMessage = QString("Certificate is exists");
        status = statusFAIL();
        data.insert("fileName", certName);
    }
    else
    {
        QString createCommand = QString("cert create %1 %2").arg(certName, certSign);
        qInfo() << "[CreateCertificateCommand] command:" << createCommand;
        
        QString result = requestToNode(createCommand);
        qInfo() << "[CreateCertificateCommand] result:" << result.simplified();
        
        info.refresh();
        
        if(info.exists()) 
        {
            qDebug() << "[CreateCertificateCommand] add cert metaData" << metaData.size();
            
            if(!metaData.isEmpty())
            {
                addMetaDataToCert(certName, metaData);
            }

            data.insert("fileName", info.fileName());
            data.insert("completeBaseName", info.completeBaseName());
            data.insert("filePath", info.filePath());
            data.insert("dirType", DapCertificateType::DefaultDir);
            data.insert("accessKeyType", DapCertificateType::PublicAndPrivate);
            
            qDebug() << "[CreateCertificateCommand] Successfully created certificate:" << certName;
        } 
        else 
        {
            errorMessage = QString("Certificate not created");
            status = statusFAIL();
            data.insert("fileName", certName);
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
            addWeb3Result(resultObj, paramsMap);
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
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

QVariantMap CreateCertificateCommand::prepareMetadata(const QVariantMap &params)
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

    qDebug() << "[CreateCertificateCommand] Prepared metadata with" << metaData.size() << "parameters";

    return metaData;
}

bool CreateCertificateCommand::validateCreateParams(const QVariantMap &params, QString &errorMessage)
{
    QString certName = params.value("certName").toString();
    QString certSign = params.value("signCert").toString();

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
        
        if(result.contains("error") || result.contains("failed"))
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
