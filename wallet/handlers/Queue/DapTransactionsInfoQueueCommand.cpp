#include "DapTransactionsInfoQueueCommand.h"
#include "DapTransactionQueueController.h"
#include "DapRequestBoundary.h"
DapTransactionsInfoQueueCommand::DapTransactionsInfoQueueCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapTransactionsInfoQueueCommand::executeCommand(const DapJsonObject& params)
{
    DapAbstractCommand::executeCommand(params);
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    QVariantMap paramsMap = Dap::toQVariantMap(params);

    QString error;
    QString queueHash = paramsMap.value(Dap::KeysParam::HASH_QUEUE_KEY).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();

    DapJsonObject resultObject;

    if(walletAddr.isEmpty() || queueHash.isEmpty())
    {
        if(walletAddr.isEmpty())
        {
            error = "The walletAddr parameter is not specified.";
        }
        if(queueHash.isEmpty())
        {
            error = "The queueHash parameter is not specified.";
        }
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
                resultObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, DapJsonValue(queueHash.toStdString()));
                resultObject.insert("walletAddr", DapJsonValue(walletAddr.toStdString()));
                QString txHash = QString::fromStdString(walletQueue[i].txHash);
                resultObject.insert("status", DapJsonValue(txHash.isEmpty() ? "in_queue" : "in_mempool"));
                if(!txHash.isEmpty())
                {
                    resultObject.insert("txHash", DapJsonValue(txHash.toStdString()));
                }
                resultObject.insert("command", DapJsonValue(walletQueue[i].commandName));
                resultObject.insert("placeQueue", DapJsonValue(i));
                resultObject.insert("time", DapJsonValue(static_cast<int64_t>(walletQueue[i].createdAt)));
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
                resultObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, DapJsonValue(queueHash.toStdString()));
                resultObject.insert("walletAddr", DapJsonValue(walletAddr.toStdString()));
                resultObject.insert("status", DapJsonValue(std::string("removed")));
                resultObject.insert("command", DapJsonValue(removed.commandName.toStdString()));
                resultObject.insert("time", DapJsonValue(static_cast<int64_t>(removed.createdAt)));
                resultObject.insert("removedAt", DapJsonValue(static_cast<int64_t>(removed.removedAt)));
                auto reason = removed.reason;
                resultObject.insert("reasonCode", DapJsonValue(DapTransactionQueueController::removalReasonToCode(reason)));
                resultObject.insert("reason", DapJsonValue(DapTransactionQueueController::removalReasonToString(reason).toStdString()));
                if(!removed.txHash.isEmpty())
                {
                    resultObject.insert("txHash", DapJsonValue(removed.txHash.toStdString()));
                }
                found = true;
                break;
            }
        }

        if(!found)
        {
            // Transaction not found in queue or removed history
            resultObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, DapJsonValue(queueHash.toStdString()));
            resultObject.insert("walletAddr", DapJsonValue(walletAddr.toStdString()));
            resultObject.insert("status", DapJsonValue(std::string("removed")));
            resultObject.insert("reasonCode", DapJsonValue(DapTransactionQueueController::removalReasonToCode(
                DapTransactionQueueController::RemovalReason::ManualRequest)));
            resultObject.insert("reason", DapJsonValue(std::string("removed_by_user")));
        }
    }

    DapJsonObject mainObj;
    if(!error.isEmpty())
    {
        mainObj.insert(ERROR_KEY, DapJsonValue(error.toStdString()));
    }
    mainObj.insert(RESULT_KEY, DapJsonValue(resultObject));

    return DapJsonValue(mainObj);
}
