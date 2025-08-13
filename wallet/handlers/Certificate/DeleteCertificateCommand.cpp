#include "DeleteCertificateCommand.h"
#include "Helpers/CommandKeys.h"

#include <QDebug>
#include <QJsonDocument>
#include <QFile>

DeleteCertificateCommand::DeleteCertificateCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
}

QVariant DeleteCertificateCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    QString errorMessage;
    
    QString status = statusOK();
    
    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString certPath = paramsMap.value(Dap::KeysParam::PATH_CERT).toString();
    
    if (!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }

    qDebug() << "[DeleteCertificateCommand] Deleting certificate:" << certName << "at path:" << certPath;
    
    QJsonObject result;
    QFile cert(certPath);
    
    if(cert.exists())
    {
        if (!cert.remove()) {
            status = statusFAIL();
            errorMessage = QString("File is not deleted. %1").arg(cert.errorString());
            qWarning() << errorMessage;
        }
        else
        {
            status = statusOK();
            errorMessage = "";
        }
    }
    else
    {
        status = statusFAIL();
        errorMessage = "File does not exist";
    }
    
    result = QJsonObject({
        { "status", status },
        { "errorMessage", errorMessage },
        { "deletedFilePath", certPath }
    });
    
    QJsonObject resultObj;
    
    if (isWeb3)
    {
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
    
    if (status == statusFAIL())
    {
        qWarning() << "[DeleteCertificateCommand] Failed to delete certificate:" << errorMessage;
    }
    else
    {
        qDebug() << "[DeleteCertificateCommand] Successfully deleted certificate:" << certName;
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
} 
