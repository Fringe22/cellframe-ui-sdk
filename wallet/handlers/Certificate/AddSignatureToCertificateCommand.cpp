#include "AddSignatureToCertificateCommand.h"
#include "Helpers/CommandKeys.h"

#include <QDebug>
#include <QJsonDocument>

AddSignatureToCertificateCommand::AddSignatureToCertificateCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[AddSignatureToCertificateCommand] Initialized with service name:" << asServiceName;
}

QVariant AddSignatureToCertificateCommand::respondToClient(const QVariant &args)
{
    // Call parent implementation
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    bool isWeb3 = paramsMap.contains(Dap::KeysParam::WEB3);
    
    qWarning() << "[AddSignatureToCertificateCommand] Add signature to certificate command is not yet implemented";
    QString errorMessage = "AddSignatureToCertificate command is not yet implemented";
    
    QJsonObject resultObj;
    
    if (isWeb3)
    {
        // Web3 response format
        resultObj = createErrorResult(errorMessage);
        addWeb3Result(resultObj, paramsMap);
    }
    else
    {
        // Standard response format
        resultObj = createErrorResult(errorMessage);
        
        // Wrap in result object
        QJsonObject resultWrapper;
        resultWrapper.insert(RESULT_KEY, resultObj);
        resultObj = resultWrapper;
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
} 