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
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    if(!controller)
    {
        qWarning() << "DapTransactionQueueController not initialized";
        QString problem = "There are problems with " + m_nameCommand;
        Q_ASSERT_X(m_parentCallback, "DapCommandStackManager", problem.toStdString().c_str());
        return m_parentCallback(args);
    }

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

    QJsonObject resultObj;
    bool isQueue = false;
    if(controller->isReady(networkName, walletName))
    {
        QString commandName = m_nameCommand;
        QString hash;

        QString problem = "There are problems with parentCallback " + m_nameCommand;
        Q_ASSERT_X(m_parentCallback, "DapCommandStackManager", problem.toStdString().c_str());
        QVariant result = m_parentCallback(args);
        QJsonDocument replyDoc = QJsonDocument::fromJson(result.toByteArray());
        QJsonObject replyObj = replyDoc.object();
        QJsonObject object = replyObj["result"].toObject();
        if(object.contains("tx_hash"))
        {
            hash = object["tx_hash"].toString();
        }
        else if(!object["success"].toBool())
        {
            if(isSelf)
            {
                controller->clearCurrentTransaction(networkName, walletName);
            }
            return result;
        }

        if(isSelf)
        {
            qDebug() << "[DapCreateTransactionCommandStack] A transaction has been created from the queue";
            controller->addTransactionHash(networkName, walletName, hash);
        }
        else
        {
            qDebug() << "[DapCreateTransactionCommandStack] A new transaction has been created and added to the queue for verification";
            controller->addNewTransaction(m_nameCommand, args.toStringList(), networkName, walletName, hash);
            isQueue = true;
        }
        return result;
    }
    else if(!isSelf)
    {
        qDebug() << "[DapCreateTransactionCommandStack] Added a transaction to the queue";
        controller->addNewTransaction(m_nameCommand, args.toStringList(), networkName, walletName);
        isQueue = true;
    }
    resultObj.insert("toQueue", isQueue);
    resultObj.insert("success", true);

    QJsonDocument resultDoc(QJsonObject({{"result", resultObj}}));
    return resultDoc.toJson();
}
