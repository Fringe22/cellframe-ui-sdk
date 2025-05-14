#include "DapTransactionsInfoQueueCommand.h"
#include "TransactionQueue/DapTransactionQueueController.h"
#include "handlers/Factory/DapWarkerFactory.h"

DapTransactionsInfoQueueCommand::DapTransactionsInfoQueueCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapTransactionsInfoQueueCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();

    auto paramsMap = args.toMap();
    QString error = "";

    QString idQueue = paramsMap.value(Dap::KeysParam::HASH_QUEUE_KEY).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();

    QJsonObject resultObject;

    if(walletAddr.isEmpty() || idQueue.isEmpty())
    {
        if(walletAddr.isEmpty()) error = "The walletAddr parameter is not specified.";
        if(idQueue.isEmpty()) error = "The idQueue parameter is not specified.";
    }
    else
    {
        if(controller->getQueue().contains(walletAddr))
        {
            const auto& walletQueue = controller->getQueue().value(walletAddr);
                int size = walletQueue.size();
                for(int i = 0; i < size; i++)
                {
                    if(walletQueue[i].queueHash != idQueue)
                    {
                        if(i == size - 1)
                        {
                            error = "The transaction with id " + idQueue + " was not found.";
                        }
                        continue;
                    }
                    resultObject.insert("idQueue", idQueue);
                    resultObject.insert("walletAddr", walletAddr);
                    QString hash = walletQueue[i].hash;
                    if(!hash.isEmpty())
                    {
                        resultObject.insert("txHash", hash);
                    }
                    resultObject.insert("command", walletQueue[i].nameCommand);
                    resultObject.insert("placeQueue", i);
                    break;
                }
        }
        else
        {
            error = "No queue found for network " + walletAddr;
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

static DapWorkerAutoRegistrar<DapTransactionsInfoQueueCommand> reg("DapTransactionsInfoQueueCommand");
