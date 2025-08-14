#include "ExportPublicCertificateToFileDirectCommand.h"
#include "CellframeNodeConfig.h"
#include "CertificateManager/DapCertificateType.h"
#include "Helpers/CommandKeys.h"

extern "C" {
#include "dap_cert.h"
#include "dap_cert_file.h"
#include "dap_common.h"
}

#include <QDebug>
#include <QJsonDocument>
#include <QFileInfo>
#include <QDir>

ExportPublicCertificateToFileDirectCommand::ExportPublicCertificateToFileDirectCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
}

QVariant ExportPublicCertificateToFileDirectCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);

    QString status = statusOK();
    QString errorMessage;

    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString certPath = paramsMap.value(Dap::KeysParam::PATH_CERT).toString();
    QString certDistPath = paramsMap.value(Dap::KeysParam::PATH_CERT_DIST).toString();

    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }

    if(certPath.isEmpty())
    {
        errorMessage = "Source certificate path is required";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }

    if(certDistPath.isEmpty())
    {
        errorMessage = "Destination path is required";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }

    QFileInfo sourceFileInfo(certPath);
    QString originalCertName = sourceFileInfo.completeBaseName();
    QString newCertName = originalCertName + "_public";
    
    qDebug() << "[ExportPublicCertificateToFileDirectCommand] Exporting certificate:" << originalCertName << "→" << newCertName << "from:" << certPath << "to directory:" << certDistPath;

    if(!sourceFileInfo.exists())
    {
        status = statusFAIL();
        errorMessage = "Source certificate file not found";

        QJsonObject result = QJsonObject(
        {
            { "fileName", sourceFileInfo.fileName() },
            { "completeBaseName", sourceFileInfo.completeBaseName() },
            { "filePath", certPath },
            { "dirType", DapCertificateType::DefaultDir },
            { "accessKeyType", DapCertificateType::Error }
        });

        QJsonObject resultObj;
        if(isWeb3)
        {
            resultObj = createErrorResult(errorMessage);
            addWeb3Result(resultObj, paramsMap);
        }
        else
        {
            resultObj = createErrorResult(errorMessage);
            QJsonObject resultWrapper;
            resultWrapper.insert(RESULT_KEY, resultObj);
            resultObj = resultWrapper;
        }

        QJsonDocument resultDoc(resultObj);
        return resultDoc.toJson();
    }

    QString targetDirectory = certDistPath;

    QDir targetDir(targetDirectory);
    if(!targetDir.exists())
    {
        if(!targetDir.mkpath(targetDirectory))
        {
            status = statusFAIL();
            errorMessage = "Failed to create target directory";
        }
    }

    QString createdFilePath = QDir(targetDirectory).absoluteFilePath(newCertName + ".dcert");
    if(status == statusOK())
    {
        QFileInfo targetFileInfo(createdFilePath);
        if(targetFileInfo.exists())
        {
            status = statusFAIL();
            errorMessage = QString("Target file already exists: %1").arg(createdFilePath);
        }
    }

    QString exportResult;
    QJsonObject result;
    
    if(status == statusOK())
    {
        // Execute direct export operation - source certificate to destination
        exportResult = exportPublicCertificateToFileDirect(certPath, newCertName, targetDirectory);

        if(exportResult.isEmpty())
        {
            QFileInfo newFileInfo(createdFilePath);
        
        if(newFileInfo.exists())
        {
            result = QJsonObject(
            {
                { "fileName", newFileInfo.fileName() },
                { "completeBaseName", newFileInfo.completeBaseName() },
                { "filePath", newFileInfo.absoluteFilePath() },
                { "dirType", DapCertificateType::DefaultDir },
                { "accessKeyType", DapCertificateType::Public } // We know it's public since we created it
            });
        }
        else
        {
            status = statusFAIL();
            errorMessage = "Certificate was saved but file not found";
            result = QJsonObject({{"fileName", newCertName + ".dcert" }});
            }

            qDebug() << "[ExportPublicCertificateToFileDirectCommand] Successfully exported certificate:" << originalCertName << "as:" << newCertName << "to:" << createdFilePath;
        }
        else
        {
            // Error occurred during export
            status = statusFAIL();
            errorMessage = QString("Export failed: %1").arg(exportResult);
            result = QJsonObject({{"fileName", newCertName }});
            qWarning() << "[ExportPublicCertificateToFileDirectCommand] Failed to export certificate:" << errorMessage;
        }
    }
    
    if(status != statusOK() && result.isEmpty())
    {
        result = QJsonObject({{"fileName", newCertName + ".dcert" }});
        qWarning() << "[ExportPublicCertificateToFileDirectCommand] Failed to export certificate:" << errorMessage;
    }

    // Prepare response
    QJsonObject resultObj;

    if(isWeb3)
    {
        // Web3 response format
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

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

QString ExportPublicCertificateToFileDirectCommand::exportPublicCertificateToFileDirect(const QString &sourceCertPath, const QString &newCertName, const QString &targetDirectory)
{
    qDebug() << "[ExportPublicCertificateToFileDirectCommand] Starting direct export - source:" << sourceCertPath << "new:" << newCertName << "dir:" << targetDirectory;

    std::string stdSourceCertPath = sourceCertPath.toStdString();
    std::string stdNewCertName = newCertName.toStdString();
    std::string stdTargetDirectory = targetDirectory.toStdString();

    auto loadResult = DapCertificateInterface::loadCertificate(stdSourceCertPath);
    if(!loadResult.success)
    {
        return QString("Failed to load source certificate: %1").arg(QString::fromStdString(loadResult.errorMessage));
    }

    qDebug() << "[ExportPublicCertificateToFileDirectCommand] Creating public certificate with name:" << QString::fromStdString(stdNewCertName);
    auto publicCertResult = DapCertificateInterface::createPublicCertificateFromCertificate(loadResult.certificate, stdNewCertName);
    if(!publicCertResult.success)
    {
        if(loadResult.certificate)
        {
            qDebug() << "[ExportPublicCertificateToFileDirectCommand] Cleaning up source certificate (loaded from file)";
            dap_cert_delete(loadResult.certificate);
        }
        return QString("Failed to create public certificate: %1").arg(QString::fromStdString(publicCertResult.errorMessage));
    }

    qDebug() << "[ExportPublicCertificateToFileDirectCommand] Saving public certificate to directory:" << QString::fromStdString(stdTargetDirectory);
    auto saveResult = DapCertificateInterface::saveCertificate(publicCertResult.certificate, stdTargetDirectory);
    qDebug() << "[ExportPublicCertificateToFileDirectCommand] Save result:" << saveResult.success << "Error:" << QString::fromStdString(saveResult.errorMessage);

    // Clean up certificates properly
    if(!saveResult.success)
    {
        if(loadResult.certificate)
        {
            qDebug() << "[ExportPublicCertificateToFileDirectCommand] Save failed, cleaning up source certificate (loaded from file)";
            dap_cert_delete(loadResult.certificate);
        }
        qDebug() << "[ExportPublicCertificateToFileDirectCommand] Public certificate (created in memory) will be cleaned up automatically";
        return QString("Failed to save public certificate: %1").arg(QString::fromStdString(saveResult.errorMessage));
    }

    qDebug() << "[ExportPublicCertificateToFileDirectCommand] Applying SDK cleanup pattern...";
    qDebug() << "[ExportPublicCertificateToFileDirectCommand] Public cert ptr:" << publicCertResult.certificate << "(created in memory - auto cleanup)";
    qDebug() << "[ExportPublicCertificateToFileDirectCommand] Source cert ptr:" << loadResult.certificate << "(loaded from file - manual cleanup)";
    
    if(loadResult.certificate)
    {
        qDebug() << "[ExportPublicCertificateToFileDirectCommand] Deleting source certificate (loaded from file)";
        dap_cert_delete(loadResult.certificate);
        qDebug() << "[ExportPublicCertificateToFileDirectCommand] Source certificate deleted successfully";
    }

    qDebug() << "[ExportPublicCertificateToFileDirectCommand] Public certificate (created in memory) will be cleaned up automatically by SDK";

    qDebug() << "[ExportPublicCertificateToFileDirectCommand] Successfully completed direct export";
    return QString();
}

DapCertificateType::AccessKeyType ExportPublicCertificateToFileDirectCommand::getAccessKeyType(const QString &certFilePath)
{
    std::string stdCertFilePath = certFilePath.toStdString();
    DapCertificateInterface::AccessKeyType interfaceResult = DapCertificateInterface::getAccessKeyType(stdCertFilePath);

    switch(interfaceResult)
    {
        case DapCertificateInterface::AccessKeyType::Public:
            return DapCertificateType::Public;
        case DapCertificateInterface::AccessKeyType::PublicAndPrivate:
            return DapCertificateType::PublicAndPrivate;
        case DapCertificateInterface::AccessKeyType::Error:
        default:
            return DapCertificateType::Error;
    }
}
