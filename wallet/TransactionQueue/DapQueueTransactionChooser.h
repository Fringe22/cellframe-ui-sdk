#pragma once

#include "handlers/Factory/DapTaskRunner.h"
#include "DapTransactionQueueController.h"
#include "handlers/Core/SessionRegistry.h"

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
                    callback(result);
                }
            };

            // Session MUST be set by the caller (via processor->setSession)
            auto* session = CommandExecution::SessionRegistry::instance()->findSession(opContext.sessionId);
            Q_ASSERT_X(session, "DapQueueTransactionChooser::sendTxWithContext",
                       qPrintable(QString("Session required for command: %1, sessionId: %2")
                                  .arg(commandTx, opContext.sessionId)));
            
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

private:
    /// Add queue-specific fields to context (queueHash, timestamps)
    static void finalizeContextForQueue(OperationContext& opContext);
    
    /// Add to queue manager, returns true if ready to execute immediately
    static bool toQueueManager(const QString& transactionName, const QVariantMap& params,
                               OperationContext& opContext, QVariant& respond);
};
