#include "DapCommandStackManager.h"
#include "TransactionQueue/DapTransactionQueueController.h"

DapCommandStackManager::DapCommandStackManager(const DapAbstractCommand *command)
    : QObject()
{
    m_nameCommand = command->getName();
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    connect(controller, &DapTransactionQueueController::toCreateTransaction, [this](const QString& nameCommand, const QStringList& paramCommand)
            {
                if(this->m_nameCommand == nameCommand)
                {
                    QString problem = "There are problems with " + m_nameCommand;
                    Q_ASSERT_X(m_commandCallback, "DapCommandStackManager", problem.toStdString().c_str());
                    QStringList withNewParam = paramCommand;
                    withNewParam.append("self");
                    m_commandCallback(std::move(withNewParam));
                }
            });
}

QVariant DapCommandStackManager::respondToClient(const QVariant &args)
{
    QString error;
    QJsonObject resultObj;
    bool isQueue = false;
    QString hash;
    QJsonValue successValue;
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    if(!controller)
    {
        qDebug() << "[TEST_QUEUE] not controller";
        qWarning() << "DapTransactionQueueController not initialized";
        QString problem = "There are problems with " + m_nameCommand;
        Q_ASSERT_X(m_parentCallback, "DapCommandStackManager", problem.toStdString().c_str());
        return m_parentCallback(args);
    }
    else
    {
        QStringList listArgument = args.toStringList();
        if(listArgument.isEmpty())
        {
            qWarning() << "No arguments";
        }

        bool isSelf = listArgument.back() == "self";

        QString problem = "There are problems with networkNameCallback " + m_nameCommand;
        Q_ASSERT_X(m_networkNameCallback, "DapCommandStackManager", problem.toStdString().c_str());
        QString networkName = m_networkNameCallback(listArgument);//[0];

        problem = "There are problems with walletNameCallback " + m_nameCommand;
        Q_ASSERT_X(m_walletNameCallback, "DapCommandStackManager", problem.toStdString().c_str());
        QString walletName = m_walletNameCallback(listArgument);//[1];

        if(controller->isReady(networkName, walletName))
        {
            QString commandName = m_nameCommand;

            QString problem = "There are problems with parentCallback " + m_nameCommand;
            Q_ASSERT_X(m_parentCallback, "DapCommandStackManager", problem.toStdString().c_str());
            QVariant result = m_parentCallback(args);
            QJsonDocument replyDoc = QJsonDocument::fromJson(result.toByteArray());
            QJsonObject replyObj = replyDoc.object();
            QJsonObject object = replyObj["result"].toObject();
            qDebug() << "[TEST_QUEUE] object from transaction = " << replyObj;
            successValue = object["success"];
            if(object.contains("tx_hash"))
            {
                hash = object["tx_hash"].toString();
                resultObj.insert("hash", hash);

                qInfo() << QString("The transaction got into the mempool and received a hash of %1").arg(hash);

                qDebug() << "[TEST_QUEUE] HASH OK";

                if(isSelf)
                {
                    qDebug() << "[DapCreateTransactionCommandStack] A transaction has been created from the queue";
                    qDebug() << "[TEST_QUEUE] is salf transaction to mempool";
                    controller->addTransactionHash(networkName, walletName, hash);
                }
                else
                {
                    qDebug() << "[DapCreateTransactionCommandStack] A new transaction has been created and added to the queue for verification";
                    qDebug() << "[TEST_QUEUE] not self new transuction with HASH";
                    controller->addNewTransaction(m_nameCommand, args.toStringList(), networkName, walletName, hash);
                    isQueue = true;
                }
            }
            else if(!successValue.toBool())
            {
                if(isSelf)
                {
                    controller->clearCurrentTransaction(networkName, walletName);
                }
                error = object["message"].toString();
                qDebug() << "[TEST_QUEUE] BAD TRANSACTION message = " << error;
            }
        }
        else if(!isSelf)
        {
            qDebug() << "[DapCreateTransactionCommandStack] Added a transaction to the queue";
            qDebug() << "[TEST_QUEUE] not self new transaction to queue";
            controller->addNewTransaction(m_nameCommand, args.toStringList(), networkName, walletName);
            isQueue = true;
        }
    }

    resultObj.insert("toQueue", hash.isEmpty() ? isQueue : false);
    resultObj.insert("success", isQueue ? true : successValue);

    QJsonDocument resultDoc;
    if(!error.isEmpty())
    {
        resultObj.insert("error", error);
    }
    resultObj.insert("result", resultObj);
    if(m_addWeb3InfoCallBack)
    {
        m_addWeb3InfoCallBack(resultObj, args);
    }
    resultDoc.setObject(resultObj);

    return resultDoc.toJson();
}
