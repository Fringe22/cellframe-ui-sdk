#include "AddSignatureToCertificateCommand.h"
#include "Helpers/CommandKeys.h"

#include <QDebug>
#include <QJsonDocument>
#include "Factory/CommandRegistration.h"

AddSignatureToCertificateCommand::AddSignatureToCertificateCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[AddSignatureToCertificateCommand] Initialized with service name:" << asServiceName;
}

QVariant AddSignatureToCertificateCommand::respondToClient(const QVariant &args)
{
    // Call parent implementation
    DapAbstractCommand::respondToClient(args);
    
    qWarning() << "[AddSignatureToCertificateCommand] Add signature to certificate command is not yet implemented";
    QString errorMessage = "AddSignatureToCertificate command is not yet implemented";
    
    QJsonObject resultObj = createErrorResult(errorMessage);
    
    QJsonObject resultWrapper;
    resultWrapper.insert(RESULT_KEY, resultObj);
    resultObj = resultWrapper;
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
} 
REGISTER_COMMAND_WRITE_NO_QUEUE(AddSignatureToCertificateCommand, "certificate")
