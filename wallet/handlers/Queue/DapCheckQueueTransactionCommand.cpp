#include "DapCheckQueueTransactionCommand.h"
#include "DapTransactionQueueController.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"

DapCheckQueueTransactionCommand::DapCheckQueueTransactionCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapCheckQueueTransactionCommand::executeCommand(const DapJsonObject& params)
{
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    QVariantMap paramsMap = Dap::toQVariantMap(params);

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
                txHash = QString::fromStdString(listTransaction[i].txHash);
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

    DapJsonObject infoObject;
    infoObject.insert("state", DapJsonValue(state.toStdString()));
    infoObject.insert("txHash", DapJsonValue(txHash.toStdString()));
    infoObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, DapJsonValue(queueHash.toStdString()));
    infoObject.insert("walletAddr", DapJsonValue(walletAddr.toStdString()));

    DapJsonObject resultObject;
    resultObject.insert(RESULT_KEY, DapJsonValue(infoObject));

    return DapJsonValue(resultObject);
}

REGISTER_COMMAND_READ(DapCheckQueueTransactionCommand, "queue")
