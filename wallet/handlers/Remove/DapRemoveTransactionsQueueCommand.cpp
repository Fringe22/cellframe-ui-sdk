#include "DapRemoveTransactionsQueueCommand.h"
#include "DapTransactionQueueController.h"
#include "Factory/CommandRegistration.h"

DapRemoveTransactionsQueueCommand::DapRemoveTransactionsQueueCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{

}

QVariant DapRemoveTransactionsQueueCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();

    QJsonObject resultObject = controller->tryRemoveTransactions(args);
    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();

}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapRemoveTransactionsQueueCommand, "transaction")
