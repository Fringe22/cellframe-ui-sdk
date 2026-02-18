#include "DapTransactionsInfoQueueCommand.h"
#include "DapTransactionQueueController.h"
#include "Factory/CommandRegistration.h"

DapTransactionsInfoQueueCommand::DapTransactionsInfoQueueCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapTransactionsInfoQueueCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();

    auto paramsMap = args.toMap();
    QString error = "";

    QString queueHash = paramsMap.value(Dap::KeysParam::HASH_QUEUE_KEY).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();

    QJsonObject resultObject;

    if(walletAddr.isEmpty() || queueHash.isEmpty())
    {
        if(walletAddr.isEmpty()) error = "The walletAddr parameter is not specified.";
        if(queueHash.isEmpty()) error = "The queueHash parameter is not specified.";
    }
    else
    {
        bool found = false;

        // Search in active queue
        if(controller->getQueue().contains(walletAddr))
        {
            const auto& walletQueue = controller->getQueue().value(walletAddr);
            int size = walletQueue.size();
            for(int i = 0; i < size; i++)
            {
                if(walletQueue[i].queueHash != queueHash)
                {
                    continue;
                }
                resultObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, queueHash);
                resultObject.insert("walletAddr", walletAddr);
                QString txHash = QString::fromStdString(walletQueue[i].txHash);
                resultObject.insert("status", txHash.isEmpty() ? "in_queue" : "in_mempool");
                if(!txHash.isEmpty())
                {
                    resultObject.insert("txHash", txHash);
                }
                resultObject.insert("command", QString::fromStdString(walletQueue[i].commandName));
                resultObject.insert("placeQueue", i);
                resultObject.insert("time", walletQueue[i].createdAt);
                found = true;
                break;
            }
        }

        // If not found in queue, search in removed history
        if(!found && controller->getRemovedHistory().contains(walletAddr))
        {
            const auto& removedList = controller->getRemovedHistory().value(walletAddr);
            for(const auto& removed: removedList)
            {
                if(removed.queueHash != queueHash)
                {
                    continue;
                }
                resultObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, queueHash);
                resultObject.insert("walletAddr", walletAddr);
                resultObject.insert("status", "removed");
                resultObject.insert("command", removed.commandName);
                resultObject.insert("time", removed.createdAt);
                resultObject.insert("removedAt", removed.removedAt);

                auto reason = removed.reason;
                resultObject.insert("reasonCode", DapTransactionQueueController::removalReasonToCode(reason));
                resultObject.insert("reason", DapTransactionQueueController::removalReasonToString(reason));

                if(!removed.txHash.isEmpty())
                {
                    resultObject.insert("txHash", removed.txHash);
                }
                found = true;
                break;
            }
        }

        if(!found)
        {
            // Transaction not found in queue or removed history
            // Treat as removed by user (manual cleanup or external removal)
            resultObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, queueHash);
            resultObject.insert("walletAddr", walletAddr);
            resultObject.insert("status", "removed");
            resultObject.insert("reasonCode", DapTransactionQueueController::removalReasonToCode(
                DapTransactionQueueController::RemovalReason::ManualRequest));
            resultObject.insert("reason", "removed_by_user");
        }
    }

    QJsonObject mainObj;
    if(!error.isEmpty())
    {
        mainObj.insert("error", error);
    }
    mainObj.insert("result", resultObject);


    QJsonDocument resultDoc;
    resultDoc.setObject(mainObj);
    return resultDoc.toJson();
}

REGISTER_COMMAND_READ(DapTransactionsInfoQueueCommand, "transaction")
