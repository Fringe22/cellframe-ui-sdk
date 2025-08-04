#include "DapPkeyShowDirectCommand.h"
#include "Helpers/CommandKeys.h"

// Include necessary SDK headers
extern "C" {
#include "dap_cert.h"
#include "dap_cert_file.h"
#include "dap_common.h"
}

#include <QDebug>
#include <QJsonDocument>

DapPkeyShowDirectCommand::DapPkeyShowDirectCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[DapPkeyShowDirectCommand] Initialized with service name:" << asServiceName;
}

QVariant DapPkeyShowDirectCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
    QString status = statusOK();
    QString errorMessage;
    
    QString certPath = paramsMap.value(Dap::KeysParam::PATH_CERT).toString();

    if(certPath.isEmpty())
    {
        errorMessage = "Certificate name or path is required";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }

    qDebug() << "[DapPkeyShowDirectCommand] Getting public key for certificate:" << certPath;
    
    QString publicKeyResult = getPublicKeyDirect(certPath);
    qInfo() << "certName pkey for cert " << certPath << "result:" << publicKeyResult.simplified();
    
    QJsonObject result;
    if(!publicKeyResult.isEmpty() && publicKeyResult.contains("0x"))
    {
        status = statusOK();
        
        result = QJsonObject({
            { "fileName", certPath },
            { "hash", publicKeyResult }
        });
    }
    else
    {
        status = statusFAIL();
        errorMessage = "No such certificate was found";
        
        result = QJsonObject({{"fileName", certPath }});
    }
    
    // Prepare response (identical format to original PkeyShowCommand)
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
        
        // Wrap in result object
        QJsonObject resultWrapper;
        resultWrapper.insert(RESULT_KEY, resultObj);
        resultObj = resultWrapper;
    }
    
    if(status == statusFAIL())
    {
        qWarning() << "[DapPkeyShowDirectCommand] Failed to show public key:" << errorMessage;
    }
    else
    {
        qDebug() << "[DapPkeyShowDirectCommand] Successfully retrieved public key for:" << certPath;
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

QString DapPkeyShowDirectCommand::getPublicKeyDirect(const QString &certPath)
{
    // Convert QString to std::string for interface call
    std::string stdCertPath = certPath.toStdString();
    
    qDebug() << "[DapPkeyShowDirectCommand] Getting public key using DapCertificateInterface for:" << certPath;
    
    // Use pure C++ interface to get public key (hex format to match original)
    auto [success, publicKey] = DapCertificateInterface::getPublicKeyFromPath(stdCertPath, "hex");
    
    if(!success)
    {
        qWarning() << "[DapPkeyShowDirectCommand] Failed to get public key for certificate:" << certPath;
        return QString();
    }
    
    // Convert std::string result to QString
    QString result = QString::fromStdString(publicKey);
    
    qDebug() << "[DapPkeyShowDirectCommand] Successfully extracted public key for certificate:" << certPath;
    return result;
}

bool DapPkeyShowDirectCommand::isFilePath(const QString &input)
{
    // Use pure C++ interface for path detection
    std::string stdInput = input.toStdString();
    return DapCertificateInterface::isFilePath(stdInput);
}

dap_cert_t* DapPkeyShowDirectCommand::loadCertificate(const QString &certPath, bool &isLoadedFromFile)
{
    // Convert QString to std::string for interface call
    std::string stdCertPath = certPath.toStdString();
    
    qDebug() << "[DapPkeyShowDirectCommand] Loading certificate using DapCertificateInterface for:" << certPath;
    
    // Use pure C++ interface to load certificate
    auto result = DapCertificateInterface::loadCertificate(stdCertPath, isLoadedFromFile);
    
    if(!result.success)
    {
        qWarning() << "[DapPkeyShowDirectCommand] Failed to load certificate:" << certPath
                   << "Error:" << QString::fromStdString(result.errorMessage);
        return nullptr;
    }
    
    qDebug() << "[DapPkeyShowDirectCommand] Successfully loaded certificate:" << certPath 
             << "From file:" << (isLoadedFromFile ? "Yes" : "No");
    
    return result.certificate;
} 
