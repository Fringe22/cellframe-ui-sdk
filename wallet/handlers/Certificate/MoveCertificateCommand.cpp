#include "MoveCertificateCommand.h"
#include "Helpers/CommandKeys.h"
#include "DapPathDefines.h"

#include <QDebug>
#include <QJsonDocument>
#include <QFile>

MoveCertificateCommand::MoveCertificateCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[MoveCertificateCommand] Initialized with service name:" << asServiceName;
}

QVariant MoveCertificateCommand::respondToClient(const QVariant &args)
{
    // Call parent implementation
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
    QString status = statusOK();
    QString errorMessage;
    
    // Extract parameters
    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString newCertName = paramsMap.value(Dap::KeysParam::CERT_NAME_NEW).toString();
    QString certPath = paramsMap.value(Dap::KeysParam::PATH_CERT).toString();
    
    // Validate parameters
    if (!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }
    
    // Execute command - move certificate (inline implementation)
    qDebug() << "[MoveCertificateCommand] Moving certificate:" << certName << "from:" << certPath;
    
    QString error;
    auto moveFile = [&error](const QString& sourceFilePath, const QString& destinationDirPath) -> bool
    {
        auto list = sourceFilePath.split('/');
        QString destPath = destinationDirPath + "/" + list.back();
        QFile destFile(destPath);
        if(destFile.exists())
        {
            qDebug() << "[MoveCertificateCommand] The file already exists.";
            return true;
        }
        
        QFile sourceFile(sourceFilePath);
        if (sourceFile.exists())
        {
            if (QFile::copy(sourceFilePath, destPath)) {
                qDebug() << "[MoveCertificateCommand] Certificate copied.";
                return true;
            } else {
                error = "Certificate not copied.";
                qDebug() << "[MoveCertificateCommand] Certificate not copied.";
                return false;
            }
        }
        else
        {
            error = "File not found.";
            qDebug() << "[MoveCertificateCommand] File not found.";
            return false;
        }
        return false;
    };
    
    if(moveFile(certPath, Dap::UiSdkDefines::CellframeNode::DEFAULT_CA_DIR))
    {
        status = statusOK();
    }
    else
    {
        status = statusFAIL();
        
        if(error.isEmpty())
        {
            errorMessage = "The certificate could not be transferred";
        }
        else
        {
            errorMessage = error;
        }
    }
    
    QJsonObject result = QJsonObject({{"fileName", certName }});
    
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
        qWarning() << "[MoveCertificateCommand] Failed to move certificate:" << errorMessage;
    }
    else
    {
        qDebug() << "[MoveCertificateCommand] Successfully moved certificate:" << certName;
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

bool MoveCertificateCommand::validateMoveParams(const QVariantMap &params, QString &errorMessage)
{
    QString certName = params.value("certName").toString();
    QString certPath = params.value("certPath").toString();
    
    if (!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name for move operation";
        return false;
    }
    
    if (certPath.isEmpty())
    {
        errorMessage = "Destination path is required for move operation";
        return false;
    }
    
    // Basic path validation
    if (certPath.contains(".."))
    {
        errorMessage = "Invalid destination path - path traversal not allowed";
        return false;
    }
    
    qDebug() << "[MoveCertificateCommand] Parameters validated successfully";
    return true;
} 