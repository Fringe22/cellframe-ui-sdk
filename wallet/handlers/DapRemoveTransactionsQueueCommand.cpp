#include "DapRemoveTransactionsQueueCommand.h"
#include "TransactionQueue/DapTransactionQueueController.h"
#include "handlers/Factory/DapWarkerFactory.h"

DapRemoveTransactionsQueueCommand::DapRemoveTransactionsQueueCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{

}

QVariant DapRemoveTransactionsQueueCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();

    QJsonObject resultObject = controller->tryRemoveTransactions(args);
    addWeb3Result(resultObject, args);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();

}

static DapWorkerAutoRegistrar<DapRemoveTransactionsQueueCommand> reg("DapRemoveTransactionsQueueCommand");
