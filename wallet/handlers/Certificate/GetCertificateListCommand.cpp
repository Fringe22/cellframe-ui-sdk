#include "GetCertificateListCommand.h"
#include "CertificateManager/DapCertificateType.h"
#include "CellframeNodeConfig.h"
#include "Helpers/CommandKeys.h"
#include "dap_cert_file.h"
#include "DapCertificateInterface.h"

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
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
    QString status = statusOK();
    QString errorMessage;
    
    qDebug() << "[GetCertificateListCommand] Executing get certificate list command";

    QString categoryFilter = paramsMap.value(Dap::KeysParam::CATEGORY_CERT).toString();
    qDebug() << "[GetCertificateListCommand] categoryFilter:" << categoryFilter;
    
    QJsonArray result;
    
    auto parseDir = [&result, &categoryFilter, this](const QString& dirPath) -> bool
    {
        QDir dir(dirPath);
        
        if(!dir.exists()) {
            qWarning() << "The directory does not exist:" << dirPath;
            return false;
        }
        
        dir.setFilter(QDir::Files | QDir::Hidden);
        dir.setSorting(QDir::Name);
        
        QFileInfoList list = dir.entryInfoList();
        
        foreach(const QFileInfo& info, list)
        {
            if(info.suffix() == "dcert") 
            {
                QString currentFileName = info.fileName();
                
                for(int i = 0; i < result.size(); i++)
                {
                    QJsonObject existingCert = result.at(i).toObject();
                    QString existingFileName = existingCert.value(Dap::CertKeys::FILE_NAME).toString();
                }
                
                QJsonObject certInfo = getSimpleCertificateInfo(info);

                bool shouldAddCertificate = true;
                if (!categoryFilter.isEmpty()) {
                    int accessType = certInfo.value(Dap::CertKeys::ACCESS_KEY_TYPE).toInt();
                    
                    if (categoryFilter == "private") {
                        shouldAddCertificate = (accessType == DapCertificateType::PublicAndPrivate);
                    } else if (categoryFilter == "public") {
                        shouldAddCertificate = (accessType == DapCertificateType::Public);
                    }
                }
                
                if (shouldAddCertificate) {
                    result.append(certInfo);
                }
            }
        }
        
        return true;
    };
    
    if(paramsMap.contains(Dap::KeysParam::CUSTOM_PATHS)) 
    {
        QVariantList customPaths = paramsMap.value(Dap::KeysParam::CUSTOM_PATHS).toList();
        qDebug() << "[GetCertificateListCommand] Processing" << customPaths.size() << "custom paths";
        
        foreach (const QVariant& pathVariant, customPaths) {
            QString customPath = pathVariant.toString();
            if (!customPath.isEmpty()) {
                qDebug() << "[GetCertificateListCommand] Processing custom path:" << customPath;
                parseDir(customPath);
            }
        }
    }
    else
    {
        QString privateCa = CellframeNodeConfig::instance()->getDefaultCADir();
        QString publicCa = CellframeNodeConfig::instance()->getShareCADir();
        parseDir(privateCa);
        parseDir(publicCa);

        qDebug() << "[GetCertificateListCommand] " << privateCa;
        qDebug() << "[GetCertificateListCommand] " << publicCa;
    }
    
    QJsonObject resultObj;
    
    if(isWeb3)
    {
        if (status == statusOK())
        {
            resultObj = createWeb3Result(result, paramsMap);
        }
        else
        {
            resultObj = createErrorResult(errorMessage);
        }
        addWeb3Result(resultObj, paramsMap);
    }
    else
    {
        if (status == statusOK())
        {
            resultObj = createSuccessResult(result);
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
        qWarning() << "[GetCertificateListCommand] Failed to get certificate list:" << errorMessage;
    }
    else
    {
        qDebug() << "[GetCertificateListCommand] Successfully retrieved" << result.size() << "certificates";
    }

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

QJsonObject GetCertificateListCommand::getSimpleCertificateInfo(const QFileInfo &info)
{
    return QJsonObject({
        { Dap::CertKeys::FILE_NAME, info.fileName() },
        { Dap::CertKeys::COMPLETE_BASE_NAME, info.completeBaseName() },
        { Dap::CertKeys::FILE_PATH, info.filePath() },
        { Dap::CertKeys::DIRECTORY, info.path() },
        { Dap::CertKeys::ACCESS_KEY_TYPE, getAccessKeyType(info.filePath()) }
    });
}

DapCertificateType::AccessKeyType GetCertificateListCommand::convertAccessKeyType(DapCertificateInterface::AccessKeyType sdkType)
{
    switch(sdkType) {
        case DapCertificateInterface::AccessKeyType::Public:
            return DapCertificateType::Public;
        case DapCertificateInterface::AccessKeyType::PublicAndPrivate:
            return DapCertificateType::PublicAndPrivate;
        case DapCertificateInterface::AccessKeyType::Error:
        default:
            return DapCertificateType::Error;
    }
}

DapCertificateType::AccessKeyType GetCertificateListCommand::getAccessKeyType(const QString &certFilePath)
{
    auto sdkResult = DapCertificateInterface::getAccessKeyType(certFilePath.toStdString());
    return convertAccessKeyType(sdkResult);
} 
