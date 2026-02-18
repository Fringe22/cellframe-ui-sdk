#include "DapNodeDumpCommand.h"
#include "DapRequestBoundary.h"
#include "RequestValidator/Node/DapNodeDumpRequest.h"
#include "Factory/CommandRegistration.h"

DapNodeDumpCommand::DapNodeDumpCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapNodeDumpCommand::respondToClient(const QVariant &args)
{
    // Check if shutting down before starting any operations
    if (isShuttingDown()) {
        qWarning() << "[" << getName() << "] Aborting respondToClient - application is shutting down";
        QJsonObject errorObj;
        errorObj.insert(ERROR_KEY, QString("Node dump operation aborted - application shutting down"));
        return QJsonDocument(errorObj).toJson();
    }

    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();

    auto net = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();

    QByteArray resultArray(Dap::toQJsonDocument(DapNodeDumpRequest(operationContext()).requestToNode(Dap::toParamMap(args.toMap()))).toJson());
    QString result(resultArray);

    QJsonObject resultObj;
    if(result.contains("node_addr"))
    {
        resultObj.insert(RESULT_KEY, result);
    }
    else
    {
        resultObj.insert(ERROR_KEY, result);
    }

    QJsonDocument resultDoc(resultObj);
    return resultDoc.toJson();
}

void DapNodeDumpCommand::forceStopAllOperations()
{
    qDebug() << "[" << getName() << "] forceStopAllOperations() called - stopping node dump operation";
    
    // Set shutdown flag to prevent new operations
    m_shuttingDown = true;
    
    // Note: HTTP requests to node are synchronous and handled by CellframeNodeHttpClient
    // The actual timeout handling is done at the HTTP client level
}

REGISTER_COMMAND_READ(DapNodeDumpCommand, "node")
