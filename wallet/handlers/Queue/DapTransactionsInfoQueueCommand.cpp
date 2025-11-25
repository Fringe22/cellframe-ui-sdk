#include "DapTransactionsInfoQueueCommand.h"
#include "DapTransactionQueueController.h"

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

    QString idQueue = paramsMap.value(Dap::KeysParam::ID_QUEUE).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();

    QJsonObject resultObject;

    if(walletAddr.isEmpty() || idQueue.isEmpty())
    {
        if(walletAddr.isEmpty()) error = "The walletAddr parameter is not specified.";
        if(idQueue.isEmpty()) error = "The idQueue parameter is not specified.";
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
                if(walletQueue[i].queueHash != idQueue)
                {
                    continue;
                }
                resultObject.insert("idQueue", idQueue);
                resultObject.insert("walletAddr", walletAddr);
                QString hash = walletQueue[i].hash;
                resultObject.insert("status", hash.isEmpty() ? "in_queue" : "in_mempool");
                if(!hash.isEmpty())
                {
                    resultObject.insert("txHash", hash);
                }
                resultObject.insert("command", walletQueue[i].nameCommand);
                resultObject.insert("placeQueue", i);
                resultObject.insert("time", walletQueue[i].time);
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
                if(removed.queueHash != idQueue)
                {
                    continue;
                }
                resultObject.insert("idQueue", idQueue);
                resultObject.insert("walletAddr", walletAddr);
                resultObject.insert("status", "removed");
                resultObject.insert("command", removed.nameCommand);
                resultObject.insert("time", removed.time);
                resultObject.insert("removedAt", removed.removedAt);

                auto reason = removed.reason;
                resultObject.insert("reasonCode", DapTransactionQueueController::removalReasonToCode(reason));
                resultObject.insert("reason", DapTransactionQueueController::removalReasonToString(reason));

                if(!removed.hash.isEmpty())
                {
                    resultObject.insert("txHash", removed.hash);
                }
                found = true;
                break;
            }
        }

        if(!found)
        {
            error = "The transaction with id " + idQueue + " was not found.";
        }
    }

    QJsonObject mainObj;
    if(!error.isEmpty())
    {
        mainObj.insert("error", error);
    }
    mainObj.insert("result", resultObject);

    addWeb3Result(mainObj, args);

    QJsonDocument resultDoc;
    resultDoc.setObject(mainObj);
    return resultDoc.toJson();
}
