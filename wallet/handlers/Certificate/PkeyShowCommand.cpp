#include "PkeyShowCommand.h"
#include "Helpers/CommandKeys.h"

#include <QDebug>
#include <QJsonDocument>

PkeyShowCommand::PkeyShowCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[PkeyShowCommand] Initialized with service name:" << asServiceName;
}

QVariant PkeyShowCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
    QString status = statusOK();
    QString errorMessage;

    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    
    if(!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }

    qDebug() << "[PkeyShowCommand] Showing private key for certificate:" << certName;
    
    QString command = QString("cert pkey show %1").arg(certName);
    qDebug() << "PkeyShowCommand command:" << command;
    
    QString cmdResult = requestToNode(command);
    qInfo() << "certName pkey for cert " << certName << "result:" << cmdResult.simplified();
    
    QJsonObject result;
    if(cmdResult.contains("0x"))
    {
        status = statusOK();
        
        result = QJsonObject({
            { "fileName", certName },
            { "hash", cmdResult }
        });
    }
    else
    {
        status = statusFAIL();
        errorMessage = "No such certificate was found";
        
        result = QJsonObject({{"fileName", certName }});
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
        qWarning() << "[PkeyShowCommand] Failed to show private key:" << errorMessage;
    }
    else
    {
        qDebug() << "[PkeyShowCommand] Successfully retrieved private key for:" << certName;
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
} 
