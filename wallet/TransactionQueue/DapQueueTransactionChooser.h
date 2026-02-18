#pragma once

#include "handlers/Factory/DapTaskRunner.h"
#include "DapTransactionQueueController.h"
#include "handlers/Core/SessionRegistry.h"
#include "CommandKeys.h"
#include <QJsonDocument>
#include <QJsonObject>

class DapQueueTransactionChooser : public QObject
{
public:
    DapQueueTransactionChooser();

    /**
     * @brief Send transaction with pre-filled OperationContext (NEW - preferred method)
     * 
     * Use this when OperationContext is already enriched by CommandRouter.
     * Only adds queue-specific fields (queueHash, timestamps) if not already set.
     * 
     * Note: Commands that need IManagerProvider access it via CommandRouter::instance()->dataManager()
     */
    static void sendTxWithContext(
        const QString& commandTx, 
        const QVariantMap& request,
        OperationContext opContext,  // Copy - will be modified for queue
        std::function<void(const QVariant&)> callback = nullptr)
    {
        QVariant respond;
        
        // Add queue-specific fields if not set
        finalizeContextForQueue(opContext);
        
        // Try to add to queue
        if (toQueueManager(commandTx, request, opContext, respond))
        {
            // Queue is ready - execute command
            auto queueCallback = [callback, opContext](const QVariant& result)
            {
                DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
                Q_ASSERT_X(controller, "DapTransactionQueueController", "Not found");
                controller->createTransactionRespond(result, opContext);
                
                if(callback)
                {
                    // Process result to add wallet_address on error and remove queueHash
                    QVariant processedResult = processTransactionResult(result, opContext);
                    callback(processedResult);
                }
            };

            // Session MUST be set by the caller (via processor->setSession)
            auto* session = CommandExecution::SessionRegistry::instance()->findSession(QString::fromStdString(opContext.sessionId));
            Q_ASSERT_X(session, "DapQueueTransactionChooser::sendTxWithContext",
                       qPrintable(QString("Session required for command: %1, sessionId: %2")
                                  .arg(commandTx, QString::fromStdString(opContext.sessionId))));
            
            // Run with operation context - params stay clean
            DapTaskRunner::runWithContext(commandTx, request, opContext, session, std::move(queueCallback));
        }
        else
        {
            // Added to queue - return queue response
            if(callback)
            {
                callback(respond);
            }
        }
    }
    
    /**
     * @brief Process transaction result to standardize error responses
     * 
     * On error (success: false):
     * - Adds wallet_address from operation context
     * - Removes queueHash from response
     */
    static QVariant processTransactionResult(const QVariant& result, const OperationContext& opContext)
    {
        QJsonDocument doc = QJsonDocument::fromJson(result.toByteArray());
        if(doc.isNull())
        {
            return result;
        }
        
        QJsonObject obj = doc.object();
        QJsonObject resultObj = obj["result"].toObject();
        
        // Check if this is an error response
        bool success = resultObj["success"].toBool(true);
        if(!success)
        {
            // Add wallet_address from operation context
            if(!opContext.walletAddress.empty())
            {
                resultObj["wallet_address"] = QString::fromStdString(opContext.walletAddress);
            }
            
            // Remove queueHash from error response
            resultObj.remove("queueHash");
            resultObj.remove(Dap::KeysParam::HASH_QUEUE_KEY);
            
            obj["result"] = resultObj;
            return QJsonDocument(obj).toJson();
        }
        
        return result;
    }

private:
    /// Add queue-specific fields to context (queueHash, timestamps)
    static void finalizeContextForQueue(OperationContext& opContext);
    
    /// Add to queue manager, returns true if ready to execute immediately
    static bool toQueueManager(const QString& transactionName, const QVariantMap& params,
                               OperationContext& opContext, QVariant& respond);
};
