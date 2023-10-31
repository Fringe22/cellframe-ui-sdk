#include "DapCreateTransactionCommandStack.h"
#include "TransactionQueue/DapTransactionQueueController.h"

DapCreateTransactionCommandStack::DapCreateTransactionCommandStack(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapCreateTransactionCommand(asServicename, parent, asCliPath)
{
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    connect(controller, &DapTransactionQueueController::toCreateTransaction, [this](const QString& nameCommand, const QStringList& paramCommand)
    {
        if(this->getName() == nameCommand)
        {
            QStringList withNewParam = paramCommand;
            withNewParam.append("self");
            this->respondToClient(std::move(withNewParam));
        }
    });
}

QVariant DapCreateTransactionCommandStack::respondToClient(const QVariant &args)
{
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    if(!controller)
    {
        qWarning() << "DapTransactionQueueController not initialized";
        return DapCreateTransactionCommand::respondToClient(args);
    }

    QStringList listArgument = args.toStringList();
    if(listArgument.isEmpty())
    {
        qWarning() << "No arguments";
    }

    bool isSelf = listArgument.back() == "self";

    QString networkName = listArgument[0];
    QJsonObject resultObj;
    bool isQueue = false;
    if(controller->isReady(networkName))
    {
        QString commandName = this->getName();
        QString hash;
        QVariant result = DapCreateTransactionCommand::respondToClient(args);
        QJsonObject object = result.toJsonObject();
        if(object.contains("tx_hash"))
        {
            hash = object["tx_hash"].toString();
        }
        else if(!object[SUCCESS].toBool())
        {
            if(isSelf)
            {
                controller->clearCurrentTransaction(networkName);
            }
            return result;
        }

        if(isSelf)
        {
            qDebug() << "[DapCreateTransactionCommandStack] A transaction has been created from the queue";
            controller->addTransactionHash(networkName, hash);
        }
        else
        {
            qDebug() << "[DapCreateTransactionCommandStack] A new transaction has been created and added to the queue for verification";
            controller->addNewTransaction(this->getName(), args.toStringList(), hash);
            isQueue = true;
        }
        return result;
    }
    else if(!isSelf)
    {
        qDebug() << "[DapCreateTransactionCommandStack] Added a transaction to the queue";
        controller->addNewTransaction(this->getName(), args.toStringList());
        isQueue = true;
    }
    resultObj.insert(TO_QUEUE, isQueue);
    resultObj.insert(SUCCESS, true);
    return std::move(resultObj);

}
