#include "ExportPublicCertificateToFileCommand.h"
#include "CellframeNodeConfig.h"
#include "CertificateManager/DapCertificateType.h"
#include "Helpers/CommandKeys.h"
#include "dap_cert_file.h"

#include <QDebug>
#include <QJsonDocument>
#include <QFileInfo>

ExportPublicCertificateToFileCommand::ExportPublicCertificateToFileCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
}

QVariant ExportPublicCertificateToFileCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
    QString status = statusOK();
    QString errorMessage;
    
    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString certPath = paramsMap.value(Dap::KeysParam::PATH_CERT).toString();
    
    // Validate certificate name
    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }
    
    // Validate export path
    if(certPath.isEmpty())
    {
        errorMessage = "Export file path is required";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }
    
    qDebug() << "[ExportPublicCertificateToFileCommand] Exporting certificate:" << certName << "to file:" << certPath;
    
    QString newCertName = QFileInfo(certPath).completeBaseName() + "_public";
    QFileInfo info(certPath);
    
    QJsonObject result;
    
    if(!info.exists()) {
        status = statusFAIL();
        errorMessage = "Certificate already exists";
        
        result = QJsonObject({
            { "fileName", newCertName + ".dcert" },
            { "completeBaseName", newCertName },
            { "filePath", certPath },
            { "dirType", DapCertificateType::DefaultDir },
            { "accessKeyType", getAccessKeyType(certPath) }
        });
    }
    else
    {
        qDebug() << "ExportPublicCertificateToFileCommand::exportPublicCertificateToFile";
        
        QString command(QString("cert create_cert_pkey %1 %2").arg(certName, newCertName));
        QString cmdResult = requestToNode(command);
        
        qInfo() << "result:" << cmdResult.simplified();
        if(!cmdResult.contains("key has been created")) {
            status = statusFAIL();
            errorMessage = "Failed to create public key";
            result = QJsonObject({
                { "fileName", newCertName + ".dcert" },
                { "completeBaseName", newCertName },
                { "filePath", certPath },
                { "dirType", DapCertificateType::DefaultDir },
                { "accessKeyType", DapCertificateType::Error }
            });
        }
        
        info.refresh();
        result = getSimpleCertificateInfo(info, DapCertificateType::DefaultDir);
    }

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
        // Standard response format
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
        qWarning() << "[ExportPublicCertificateToFileCommand] Failed to export certificate:" << errorMessage;
    }
    else
    {
        qDebug() << "[ExportPublicCertificateToFileCommand] Successfully exported certificate:" << certName;
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

QJsonObject ExportPublicCertificateToFileCommand::getSimpleCertificateInfo(const QFileInfo &info, const DapCertificateType::DirType& dirType)
{
    return QJsonObject({
        { "fileName", info.fileName() },
        { "completeBaseName", info.completeBaseName() },
        { "filePath", info.filePath() },
        { "dirType", dirType },
        { "accessKeyType", getAccessKeyType(info.filePath()) }
    });
}

DapCertificateType::AccessKeyType ExportPublicCertificateToFileCommand::getAccessKeyType(const QString &certFilePath)
{
    dap_cert_t* certFile = dap_cert_file_load(qPrintable(certFilePath));
    if(certFile == nullptr) {
        qCritical() << "file not open" << certFilePath;
        return DapCertificateType::Error;
    }
    
    int privateKeySize = certFile->enc_key->priv_key_data_size;
    int publicKeySize = certFile->enc_key->pub_key_data_size;
    
    DapCertificateType::AccessKeyType result;
    if(privateKeySize == 0 && publicKeySize > 0)
        result = DapCertificateType::Public;
    else if(privateKeySize > 0 && publicKeySize > 0)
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
