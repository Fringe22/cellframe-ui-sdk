#include "DapTransactionsInfoQueueCommand.h"
#include "TransactionQueue/DapTransactionQueueController.h"

DapTransactionsInfoQueueCommand::DapTransactionsInfoQueueCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QVariant DapTransactionsInfoQueueCommand::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();

    auto resultObject = controller->getInfoTransaction(args);
    addWeb3Result(resultObject, args);

    QJsonDocument resultDoc;
    resultDoc.setObject(resultObject);
    return resultDoc.toJson();
}

