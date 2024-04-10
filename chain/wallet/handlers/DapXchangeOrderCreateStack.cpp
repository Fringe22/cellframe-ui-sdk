#include "DapXchangeOrderCreateStack.h"
#include "TransactionQueue/DapTransactionQueueController.h"

DapXchangeOrderCreateStack::DapXchangeOrderCreateStack(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapXchangeOrderCreate(asServicename, parent, asCliPath)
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

QVariant DapXchangeOrderCreateStack::respondToClient(const QVariant &args)
{
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    if(!controller)
    {
        qWarning() << "DapTransactionQueueController not initialized";
        return DapXchangeOrderCreate::respondToClient(args);
    }

    QStringList listArgument = args.toStringList();
    if(listArgument.isEmpty())
    {
        qWarning() << "No arguments";
    }

    bool isSelf = listArgument.back() == "self";

    QString networkName = listArgument[0];
    QString walletName = listArgument[3];
    QJsonObject resultObj;
    bool isQueue = false;
    if(controller->isReady(networkName, walletName))
    {
        QString commandName = this->getName();
        QString hash;
        QVariant result = DapXchangeOrderCreate::respondToClient(args);
        QJsonDocument replyDoc = QJsonDocument::fromJson(result.toByteArray());
        QJsonObject replyObj = replyDoc.object();
        QJsonObject object = replyObj[RESULT_KEY].toObject();
        if(object.contains(HASH))
        {
            hash = object[HASH].toString();
        }
        else if(!object[SUCCESS].toBool())
        {
            if(isSelf)
            {
               controller->clearCurrentTransaction(networkName, walletName);
            }
            return result;
        }

        if(isSelf)
        {
            qDebug() << "[DapXchangeOrderCreateStack] A transaction has been created from the queue";
            controller->addTransactionHash(networkName, walletName, hash);
        }
        else
        {
            qDebug() << "[DapXchangeOrderCreateStack] A new transaction has been created and added to the queue for verification";
            controller->addNewTransaction(this->getName(), args.toStringList(), networkName, walletName, hash);
            isQueue = true;
        }
        return result;
    }
    else if(!isSelf)
    {
        qDebug() << "[DapXchangeOrderCreateStack] Added a transaction to the queue";
        controller->addNewTransaction(this->getName(), args.toStringList(), networkName, walletName);
        isQueue = true;
    }
    resultObj.insert(TO_QUEUE, isQueue);
    resultObj.insert(SUCCESS, true);

    QJsonDocument resultDoc(QJsonObject({{RESULT_KEY, resultObj}}));
    return resultDoc.toJson();
}
