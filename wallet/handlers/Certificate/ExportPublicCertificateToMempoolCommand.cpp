#include "ExportPublicCertificateToMempoolCommand.h"
#include "Helpers/CommandKeys.h"

#include <QDebug>
#include <QJsonDocument>
#include "Factory/CommandRegistration.h"

ExportPublicCertificateToMempoolCommand::ExportPublicCertificateToMempoolCommand(const QString &asServiceName, QObject *parent)
    : DapAbstractCertificateCommand(asServiceName, parent)
{
    qDebug() << "[ExportPublicCertificateToMempoolCommand] Initialized with service name:" << asServiceName;
}

QVariant ExportPublicCertificateToMempoolCommand::respondToClient(const QVariant &args)
{
    // Call parent implementation
    DapAbstractCommand::respondToClient(args);
    
    QVariantMap paramsMap = args.toMap();
    
    // TODO: Implement export to mempool logic
    qDebug() << "[ExportPublicCertificateToMempoolCommand] Export to mempool functionality not yet implemented";
    
    QString errorMessage = "Export to mempool functionality not yet implemented";
    
    QString status = statusOK();
    
    // Extract parameters
    QString certName = paramsMap.value(Dap::KeysParam::CERT_NAME).toString();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();
    
    // Validate certificate name
    if (!isValidCertName(certName))
    {
        errorMessage = "Invalid certificate name provided";
        QJsonObject failObj = createErrorResult(errorMessage);
        QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, failObj}}));
        return resultDoc.toJson();
    }
    
    // Use default network if not provided
    if (network.isEmpty()) {
        network = "kelvin-testnet"; // Default network
    }
    
    // Execute command - export public certificate to mempool (inline implementation)
    qDebug() << "[ExportPublicCertificateToMempoolCommand] Exporting certificate:" << certName << "to mempool on network:" << network;
    
    QString command(QString("mempool_add_ca -net %1 -ca_name %2").arg(network).arg(certName));
    
    QString cmdResult = requestToNode(command); // WARNING: Response is usually empty
    
    QJsonObject result;
    if (cmdResult.isEmpty()) {
        // Empty result is normal for this command
        result = QJsonObject({
            { "network", network },
            { "certName", certName },
            { "status", "submitted" }
        });
    } else {
        // If there's a response, include it
        result = QJsonObject({
            { "network", network },
            { "certName", certName },
            { "status", "submitted" },
            { "response", cmdResult }
        });
    }

    QJsonObject resultObj;
    
    if(status == statusOK())
    {
        resultObj.insert(RESULT_KEY, createSuccessResult(result));
    }
    else
    {
        resultObj.insert(ERROR_KEY, createErrorResult(errorMessage));
    }

    
    if (status == statusFAIL())
    {
        qWarning() << "[ExportPublicCertificateToMempoolCommand] Failed to export certificate:" << errorMessage;
    }
    else
    {
        qDebug() << "[ExportPublicCertificateToMempoolCommand] Successfully exported certificate:" << certName << "to network:" << network;
    }
    
    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

REGISTER_COMMAND_WRITE_NO_QUEUE(ExportPublicCertificateToMempoolCommand, "certificate")
