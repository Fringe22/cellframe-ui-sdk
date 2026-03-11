#include "DapQueueTransactionChooser.h"

#include "CommandKeys.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QVariantMap>
#include <QDateTime>
#include "DapHashGenerator.h"
#include "DapAbstractCommand.h"
#include "handlers/Core/SessionRegistry.h"

#define DEBUG qDebug() << "[DapQueueTransactionChooser]"
#define WARNING qWarning() << "[DapQueueTransactionChooser]"

DapQueueTransactionChooser::DapQueueTransactionChooser()
    : QObject()
{}

void DapQueueTransactionChooser::finalizeContextForQueue(
    OperationContext& opContext)
{
    // Generate queue hash if not set
    if (opContext.queueHash.empty()) {
        opContext.queueHash = DapHashGenerator::getHash().toStdString();
    }
    
    // Set timestamps if not set
    if (opContext.createdAt == 0) {
        opContext.createdAt = QDateTime::currentSecsSinceEpoch();
    }
    if (opContext.startTime == 0) {
        opContext.startTime = QDateTime::currentSecsSinceEpoch();  // Use seconds to match TIMEOUT_TRANSACTION
    }
    
    // Set session ID - default to UI session if not set elsewhere
    if (opContext.sessionId.empty()) {
        opContext.sessionId = CommandExecution::SessionRegistry::UI_SESSION_ID;
    }
    
    DEBUG << "Finalized context for queue:"
          << "command=" << opContext.commandName
          << "queueHash=" << opContext.queueHash
          << "sessionId=" << opContext.sessionId
          << "walletAddress=" << QString::fromStdString(opContext.effectiveParams.count("walletAddress") ? opContext.effectiveParams.at("walletAddress") : "");
}

bool DapQueueTransactionChooser::toQueueManager(
    const QString& transactionName, 
    const QVariantMap& params,
    OperationContext& opContext,
    QVariant& respond)
{
    Q_UNUSED(transactionName);  // Already in opContext.commandName
    
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    Q_ASSERT_X(controller, "DapTransactionQueueController", "Not found");

    if (params.isEmpty()) {
        qWarning() << "[Queue] No arguments";
    }
    
    // Wallet address from context (queue key)
    QString walletAddr = QString::fromStdString(opContext.walletAddress);
    if (walletAddr.isEmpty()) {
        WARNING << "No wallet address in operation context";
        return false;
    }
    
    bool isReady = controller->isReady(walletAddr);
    
    // Add operation to queue
    controller->addOperation(opContext, !isReady);
    
    if (isReady) {
        DEBUG << "Queue is ready, executing immediately";
        return true;
    }
    
    DEBUG << "Added to queue:" << opContext.queueHash << "sessionId:" << opContext.sessionId;

    // Build queue response
    QJsonObject resultObj;
    resultObj.insert(Dap::KeysParam::HASH_QUEUE_KEY, QString::fromStdString(opContext.queueHash));
    resultObj.insert("idQueue", QString::fromStdString(opContext.queueHash));
    resultObj.insert("toQueue", true);
    resultObj.insert("success", true);

    QJsonDocument resultDoc;
    QJsonObject mainObject;
    mainObject.insert(Dap::JsonKeys::RESULT_KEY, resultObj);
    resultDoc.setObject(mainObject);

    respond = resultDoc.toJson();
    return false;
}
