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
    if (opContext.queueHash.isEmpty()) {
        opContext.queueHash = DapHashGenerator::getHash();
    }
    
    // Set timestamps if not set
    if (opContext.createdAt == 0) {
        opContext.createdAt = QDateTime::currentSecsSinceEpoch();
    }
    if (opContext.startTime == 0) {
        opContext.startTime = QDateTime::currentMSecsSinceEpoch();
    }
    
    // Set session ID - default to UI session if not set elsewhere
    if (opContext.sessionId.isEmpty()) {
        opContext.sessionId = CommandExecution::SessionRegistry::UI_SESSION_ID;
    }
    
    DEBUG << "Finalized context for queue:"
          << "command=" << opContext.commandName
          << "queueHash=" << opContext.queueHash
          << "sessionId=" << opContext.sessionId
          << "walletAddress=" << opContext.effectiveParams.value("walletAddress").toString();
}

void DapQueueTransactionChooser::fillOperationContext(
    const QString& commandTx, 
    const QVariantMap& request,
    const CommonWallet::WalletInfo& walletInfo,
    OperationContext& opContext)
{
    // Command identity
    opContext.commandName = commandTx;
    opContext.bootstrapParams = request;
    
    // Get wallet info
    QString walletName = request.value(Dap::KeysParam::WALLET_NAME).toString();
    QString network = request.value(Dap::KeysParam::NETWORK_NAME).toString();
    
    if (walletName.isEmpty() || network.isEmpty()) {
        WARNING << "wallet name or network is empty";
        return;
    }
    
    if (!walletInfo.walletInfo.contains(network)) {
        WARNING << QString("No wallet data for network %1").arg(network);
        return;
    }
    
    // Build effective params from bootstrap
    QVariantMap effective = request;
    
    // Add wallet address if not provided
    QString walletAddress = effective.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    if (walletAddress.isEmpty()) {
        walletAddress = walletInfo.walletInfo.value(network).address;
        effective.insert(Dap::KeysParam::WALLET_ADDRESS, walletAddress);
    }
    
    // Service flags
    opContext.needsSign = !walletInfo.isNodeWallet;
    if (!walletInfo.isNodeWallet) {
        opContext.walletPath = walletInfo.path;
        effective.insert(Dap::KeysParam::WALLET_PATH, walletInfo.path);
    }
    effective.insert(Dap::KeysParam::NEED_SIGN_KEY, opContext.needsSign);
    
    // Store effective params
    opContext.effectiveParams = effective;
    
    // Add queue-specific fields
    finalizeContextForQueue(opContext);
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
    QString walletAddr = opContext.walletAddress;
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
    resultObj.insert(Dap::KeysParam::HASH_QUEUE_KEY, opContext.queueHash);
    resultObj.insert("idQueue", opContext.queueHash);
    resultObj.insert("toQueue", true);
    resultObj.insert("success", true);

    QJsonDocument resultDoc;
    QJsonObject mainObject;
    mainObject.insert(Dap::JsonKeys::RESULT_KEY, resultObj);
    resultDoc.setObject(mainObject);

    respond = resultDoc.toJson();
    return false;
}

// Legacy function - kept for backward compatibility
bool DapQueueTransactionChooser::updateParams(const QString& commandTx, QVariantMap& request, 
                                               const CommonWallet::WalletInfo& walletInfo)
{
    Q_UNUSED(commandTx);
    
    QString walletName = request.value(Dap::KeysParam::WALLET_NAME).toString();
    if (walletName.isEmpty()) {
        WARNING << "wallet name is empty";
        return false;
    }

    QString network = request.value(Dap::KeysParam::NETWORK_NAME).toString();
    if (network.isEmpty()) {
        WARNING << "network is empty";
        return false;
    }
    
    if (!walletInfo.walletInfo.contains(network)) {
        WARNING << QString("No wallet data for network %1").arg(network);
        return false;
    }
    
    QString address = walletInfo.walletInfo.value(network).address;
    if (address.isEmpty()) {
        WARNING << "wallet address is empty";
        return false;
    }
    
    request.insert(Dap::KeysParam::WALLET_ADDRESS, address);
    
    if (!walletInfo.isNodeWallet) {
        request.insert(Dap::KeysParam::NEED_SIGN_KEY, "notSign");
        request.insert(Dap::KeysParam::WALLET_PATH, walletInfo.path);
    }
    
    return true;
}
