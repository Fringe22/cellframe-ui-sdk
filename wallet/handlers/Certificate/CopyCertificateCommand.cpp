#include "CopyCertificateCommand.h"
#include "Helpers/CommandKeys.h"
#include "DapPathDefines.h"

#include <QDebug>
#include <QJsonDocument>
#include <QFile>
#include <QDir>

CopyCertificateCommand::CopyCertificateCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[CopyCertificateCommand] Initialized with service name:" << asServiceName;
}

QVariant CopyCertificateCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
    QString status = statusOK();
    QString errorMessage;

    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString newCertName = paramsMap.value(Dap::KeysParam::CERT_NAME_NEW).toString();
    QString certPath = paramsMap.value(Dap::KeysParam::PATH_CERT).toString();

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }
    
    qDebug() << "[CopyCertificateCommand] Copying certificate:" << certName << "from:" << certPath;
    
    QString error;
    auto copyFile = [&error](const QString& sourceFilePath, const QString& destinationDirPath) -> bool
    {
        QDir destinationDir(destinationDirPath);
        if(!destinationDir.exists())
        {
            qDebug() << "[CopyCertificateCommand] Destination directory does not exist, creating:" << destinationDirPath;
            if(!destinationDir.mkpath(destinationDirPath))
            {
                error = "Failed to create destination directory: " + destinationDirPath;
                qDebug() << "[CopyCertificateCommand] Failed to create destination directory:" << destinationDirPath;
                return false;
            }
            qDebug() << "[CopyCertificateCommand] Successfully created destination directory:" << destinationDirPath;
        }
        
        auto list = sourceFilePath.split('/');
        QString destPath = destinationDirPath + "/" + list.back();
        QFile destFile(destPath);
        if(destFile.exists())
        {
            error = "A certificate with that name already exists. Import failed.";
            qDebug() << "[CopyCertificateCommand] The file already exists at destination:" << destPath;
            return false;
        }
        
        QFile sourceFile(sourceFilePath);
        if(sourceFile.exists())
        {
            if(QFile::copy(sourceFilePath, destPath))
            {
                qDebug() << "[CopyCertificateCommand] Certificate copied.";
                return true;
            }
            else
            {
                error = "Certificate not copied.";
                qDebug() << "[CopyCertificateCommand] Certificate not copied.";
                return false;
            }
        }
        else
        {
            error = "File not found.";
            qDebug() << "[CopyCertificateCommand] File not found.";
            return false;
        }
        return false;
    };
    
    QString destinationPath = paramsMap.value(Dap::KeysParam::PATH_CERT_DIST).toString();
    if(destinationPath.isEmpty())
    {
        destinationPath = Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR;
    }

    if(copyFile(certPath, destinationPath))
    {
        status = statusOK();
    }
    else
    {
        status = statusFAIL();
        
        if(error.isEmpty())
        {
            errorMessage = "The certificate could not be copied";
        }
        else
        {
            errorMessage = error;
        }
    }
    
    QJsonObject result = QJsonObject({{"fileName", certName }});

    QJsonObject resultObj;
    
    if(isWeb3)
    {
        if(status == statusOK())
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
        if(status == statusOK())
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
        qWarning() << "[CopyCertificateCommand] Failed to copy certificate:" << errorMessage;
    }
    else
    {
        qDebug() << "[CopyCertificateCommand] Successfully copied certificate:" << certName;
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

bool CopyCertificateCommand::validateCopyParams(const QVariantMap &params, QString &errorMessage)
{
    QString certName = params.value("certName").toString();
    QString certPath = params.value("certPath").toString();
    
    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name for copy operation";
        return false;
    }
    
    if(certPath.isEmpty())
    {
        errorMessage = "Destination path is required for copy operation";
        return false;
    }
    
    if(certPath.contains(".."))
    {
        errorMessage = "Invalid destination path - path traversal not allowed";
        return false;
    }
    
    qDebug() << "[CopyCertificateCommand] Parameters validated successfully";
    return true;
} 