#include "DapCheckQueueTransactionCommand.h"
#include "TransactionQueue/DapTransactionQueueController.h"
#include "handlers/Factory/DapWarkerFactory.h"
#include <QString>

DapCheckQueueTransactionCommand::DapCheckQueueTransactionCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapCheckQueueTransactionCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();

    auto paramsMap = args.toMap();
    /// 0 - queueHash
    /// 1 - walletAddr

    QString queueHash = paramsMap.value(Dap::KeysParam::HASH_QUEUE_KEY).toString();
    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    QString txHash;
    QString state;
    int count = -1;
    const auto& queue = controller->getQueue();
    if(queue.contains(walletAddr))
    {
        const auto& listTransaction = queue.value(walletAddr);
        for(int i = 0; i < listTransaction.size(); i++)
        {
            if(listTransaction[i].queueHash == queueHash)
            {
                txHash = listTransaction[i].hash;
                count = i;
                break;
            }
        }
    }

    if(count == 0)
    {
        state = "mempool";
    }
    else if(count > 0)
    {
        state = "queue";
    }
    else
    {
        state = "notFound";
    }

    QJsonObject resultObject, infoObject;
    infoObject.insert("state", state);
    infoObject.insert("txHash", txHash);
    infoObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, queueHash);
    infoObject.insert("walletAddr", walletAddr);

    resultObject.insert(RESULT_KEY, infoObject);
    addWeb3Result(resultObject, args);
    QJsonDocument resultDoc(resultObject);
    return resultDoc.toJson();
}

static DapWorkerAutoRegistrar<DapCheckQueueTransactionCommand> reg("DapCheckQueueTransactionCommand");
