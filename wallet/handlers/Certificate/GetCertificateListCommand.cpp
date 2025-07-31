#include "GetCertificateListCommand.h"
#include "CertificateManager/DapCertificateType.h"
#include "CellframeNodeConfig.h"
#include "Helpers/CommandKeys.h"
#include "dap_cert_file.h"

#include <QDebug>
#include <QJsonDocument>
#include <QDir>
#include <QFileInfo>

GetCertificateListCommand::GetCertificateListCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[GetCertificateListCommand] Initialized with service name:" << asServiceName;
}

QVariant GetCertificateListCommand::respondToClient(const QVariant &args)
{
    // Call parent implementation
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
    QString status = statusOK();
    QString errorMessage;
    
    // Execute command - get certificate list (inline implementation)
    qDebug() << "[GetCertificateListCommand] Executing get certificate list command";
    
    QJsonArray result;
    
    // Lambda to parse directory
    auto parseDir = [&result, this](const QString& dirPath, const DapCertificateType::DirType& dirType) -> bool
    {
        QDir dir(dirPath);
        
        if (!dir.exists()) {
            qWarning() << "The directory does not exist:" << dirPath;
            return false;
        }
        
        dir.setFilter(QDir::Files | QDir::Hidden);
        dir.setSorting(QDir::Name);
        
        QFileInfoList list = dir.entryInfoList();
        
        foreach (const QFileInfo& info, list) {
            if (info.suffix() == "dcert") {
                result.append(getSimpleCertificateInfo(info, dirType));
            }
        }
        
        return true;
    };
    
    // Get certificate directories
    QString privateCa = CellframeNodeConfig::instance()->getDefaultCADir();
    QString publicCa = CellframeNodeConfig::instance()->getShareCADir();
    
    parseDir(privateCa, DapCertificateType::DefaultDir);
    parseDir(publicCa, DapCertificateType::ShareDir);
    
    qDebug() << "[CellframeNodeConfig::instance()->getDefaultCADir()] " << privateCa;
    qDebug() << "[CellframeNodeConfig::instance()->getShareCADir()] " << publicCa;
    
    // Remove duplicates (private certificate overrides public)
    for(int i = 0; i < result.count(); i++)
    {
        for(int j = 0; j < result.count(); j++)
        {
            if(result.at(i).toObject().value("fileName").toString() == result.at(j).toObject().value("fileName").toString())
            {
                if(result.at(i).toObject().value("dirType").toInt() != result.at(j).toObject().value("dirType").toInt())
                {
                    if(result.at(i).toObject().value("dirType").toInt())
                        result.removeAt(i);
                    else
                        result.removeAt(j);
                    
                    i--;
                    j--;
                    break;
                }
            }
        }
    }
    
    // Prepare response
    QJsonObject resultObj;
    
    if (isWeb3)
    {
        // Web3 response format
        if (status == statusOK())
        {
            resultObj = createWeb3Result(result, paramsMap);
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
            resultObj = createSuccessResult(result);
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
    
    if (status == statusFAIL())
    {
        qWarning() << "[GetCertificateListCommand] Failed to get certificate list:" << errorMessage;
    }
    else
    {
        qDebug() << "[GetCertificateListCommand] Successfully retrieved" << result.size() << "certificates";
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

QJsonObject GetCertificateListCommand::getSimpleCertificateInfo(const QFileInfo &info, const DapCertificateType::DirType& dirType)
{
    return QJsonObject({
        { "fileName", info.fileName() },
        { "completeBaseName", info.completeBaseName() },
        { "filePath", info.filePath() },
        { "dirType", dirType },
        { "accessKeyType", getAccessKeyType(info.filePath()) }
    });
}

DapCertificateType::AccessKeyType GetCertificateListCommand::getAccessKeyType(const QString &certFilePath)
{
    dap_cert_t* certFile = dap_cert_file_load(qPrintable(certFilePath));
    if (certFile == nullptr) {
        qCritical() << "file not open" << certFilePath;
        return DapCertificateType::Error;
    }
    
    int privateKeySize = certFile->enc_key->priv_key_data_size;
    int publicKeySize = certFile->enc_key->pub_key_data_size;
    
    qDebug() << "GetCertificateListCommand::getAccessKeyType"
             << "name" << certFile->name
             << "privateKeySize" << privateKeySize
             << "publicKeySize" << publicKeySize;
    
    DapCertificateType::AccessKeyType result;
    if (privateKeySize == 0 && publicKeySize > 0)
        result = DapCertificateType::Public;
    else if (privateKeySize > 0 && publicKeySize > 0)
        result = DapCertificateType::PublicAndPrivate;
    else
    {
        qWarning() << "Wrong Certificate!" << "privateKeySize" << privateKeySize
                   << "publicKeySize" << publicKeySize;
        result = DapCertificateType::Error;
    }
    
    dap_cert_delete(certFile);
    return result;
} 