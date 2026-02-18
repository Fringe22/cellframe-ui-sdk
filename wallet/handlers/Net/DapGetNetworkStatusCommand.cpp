#include "DapGetNetworkStatusCommand.h"
#include "Response/DapNetworkStatusResponse.h"

#include <QRegularExpression>
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"

const QString DapGetNetworkStatusCommand::NAME = "name";
const QString DapGetNetworkStatusCommand::STATE = "state";
const QString DapGetNetworkStatusCommand::TARGET_STATE = "targetState";
const QString DapGetNetworkStatusCommand::ACTIVE_LINKS_COUNT = "activeLinksCount";
const QString DapGetNetworkStatusCommand::LINKS_COUNT = "linksCount";
const QString DapGetNetworkStatusCommand::NODE_ADDRESS = "nodeAddress";

DapGetNetworkStatusCommand::DapGetNetworkStatusCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapGetNetworkStatusCommand::respondToClient(const QVariant &args)
{
    // Check if shutting down before starting any operations
    if (isShuttingDown()) {
        qWarning() << "[" << getName() << "] Aborting respondToClient - application is shutting down";
        QJsonObject errorObj;
        errorObj.insert(ERROR_KEY, QString("Network status request aborted - application shutting down"));
        return QJsonDocument(errorObj).toJson();
    }

    DapAbstractCommand::respondToClient(args);

    QVariantMap paramsMap = args.toMap();
    // Add nodeUrl from operation context for request routing
    paramsMap[Dap::KeysParam::NODE_URL] = nodeUrl();
    
    std::string errorMsg;

    auto result = DapNetworkStatusResponse().getNetworkStatus(Dap::toParamMap(paramsMap), &errorMsg);

    QJsonObject resultObj({
                                {NAME               , QString::fromStdString(result.network)},
                                {STATE              , QString::fromStdString(result.currantState)},
                                {TARGET_STATE       , QString::fromStdString(result.targetState)},
                                {NODE_ADDRESS       , QString::fromStdString(result.currentAddress)}
                            });

    resultObj.insert(ACTIVE_LINKS_COUNT, QString::fromStdString(result.activeLinks));
    resultObj.insert(LINKS_COUNT, QString::fromStdString(result.totalLinks));


    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObj}}));
    return resultDoc.toJson();
}

void DapGetNetworkStatusCommand::forceStopAllOperations()
{
    qDebug() << "[" << getName() << "] forceStopAllOperations() called - stopping network status request";
    
    // Set shutdown flag to prevent new operations
    m_shuttingDown = true;
    
    // Note: HTTP requests to node are synchronous and handled by CellframeNodeHttpClient
    // The actual timeout handling is done at the HTTP client level
}

REGISTER_COMMAND_READ(DapGetNetworkStatusCommand, "network")
