#include "DapQueueTransactionChooser.h"

#include "CommandKeys.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QVariantMap>
#include "Helpers/DapHashGenerator.h"
#include "handlers/DapAbstractCommand.h"

#define DEBUG qDebug() << "[DapQueueTransactionChooser] "
#define WARNING qWarning() << "[DapQueueTransactionChooser] "

DapQueueTransactionChooser::DapQueueTransactionChooser()
    :DapTransactionChooser()
{}

bool DapQueueTransactionChooser::toQueueManager(const QString &transactionName, QVariantMap &paramsMap, QVariant& respond)
{
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    Q_ASSERT_X(controller, "DapTransactionQueueController", "Not found");

    if(paramsMap.isEmpty())
    {
        qWarning() << "[Queue] No arguments";
    }
    QString queueHash = DapHashGenerator::getHash();
    paramsMap.insert(Dap::KeysParam::HASH_QUEUE_KEY, queueHash);

    QString walletAddr = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();

    controller->addNewTransaction(transactionName, paramsMap, walletAddr, "", queueHash);

    bool isReady = controller->isReady(walletAddr);
    if(isReady)
    {
        qDebug() << "[Queue] [DapQueueTransactionChooser] isReady";
        return true;
    }
    else
    {
        qDebug() << "[Queue] [DapQueueTransactionChooser] Added a transaction to the queue";
    }

    QJsonObject resultObj;

    resultObj.insert("idQueue", queueHash);
    resultObj.insert("toQueue", true);
    resultObj.insert("success", true);

    QJsonDocument resultDoc;
    QJsonObject mainObject;

    mainObject.insert(Dap::JsonKeys::RESULT_KEY, resultObj);
    DapAbstractCommand::addWeb3Result(mainObject, paramsMap);
    resultDoc.setObject(mainObject);

    respond = std::move(resultDoc.toJson());
    return false;
}

