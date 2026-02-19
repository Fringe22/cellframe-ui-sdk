#include "DapRemoveTransactionsQueueCommand.h"
#include "DapTransactionQueueController.h"
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <QJsonDocument>

#define LOG_TAG "DapRemoveTransactionsQueueCommand"

DapRemoveTransactionsQueueCommand::DapRemoveTransactionsQueueCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

DapJsonValue DapRemoveTransactionsQueueCommand::executeCommand(const DapJsonObject& params)
{
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    QVariant qParams = Dap::toQVariant(DapJsonValue(params));
    QJsonObject resultObject = controller->tryRemoveTransactions(qParams);
    DapJsonDocument dapDoc = DapJsonDocument::fromJson(
        QJsonDocument(resultObject).toJson(QJsonDocument::Compact).toStdString());
    return DapJsonValue(dapDoc.object());
}

REGISTER_COMMAND_WRITE_NO_QUEUE(DapRemoveTransactionsQueueCommand, "transaction")
