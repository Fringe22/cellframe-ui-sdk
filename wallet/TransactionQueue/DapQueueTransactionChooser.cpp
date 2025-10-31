#include "DapQueueTransactionChooser.h"

#include "CommandKeys.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QVariantMap>
#include "DapHashGenerator.h"
#include "DapAbstractCommand.h"

#define DEBUG qDebug() << "[DapQueueTransactionChooser] "
#define WARNING qWarning() << "[DapQueueTransactionChooser] "

DapQueueTransactionChooser::DapQueueTransactionChooser()
    :QObject()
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
    bool isReady = controller->isReady(walletAddr);
    controller->addNewTransaction(transactionName, paramsMap, walletAddr, "", queueHash, !isReady);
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

bool DapQueueTransactionChooser::updateParams(const QString &commandTx, QVariantMap &request, const CommonWallet::WalletInfo &walletInfo)
{
    QString walletName = request.value(Dap::KeysParam::WALLET_NAME).toString();
    if(walletName.isEmpty())
    {
        WARNING << " wallet name is empty.";
        return false;
    }

    const auto& wallet = walletInfo;

    QString network = request.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        WARNING << "The network was not found in the list.";
        return false;
    }
    if(!wallet.walletInfo.contains(network))
    {
        WARNING << QString("There is no data about the wallet balance for the %1 network.").arg(network);
        return false;
    }
    QString address = wallet.walletInfo.value(network).address;
    if(address.isEmpty())
    {
        WARNING << "The wallet address for the network was not found.";
        return false;
    }
    request.insert(Dap::KeysParam::WALLET_ADDRESS, address);
    // ALWAYS add wallet_path (required by SDK for shared funds transactions)
    request.insert(Dap::KeysParam::WALLET_PATH, wallet.path);
    
    bool isNodeWallet = wallet.isNodeWallet;
    if(!isNodeWallet)
    {
        // Regular wallet → needs client-side signing
        request.insert(Dap::KeysParam::NEED_SIGN_KEY, true);
    }
    // Node wallet → do NOT add NEED_SIGN_KEY parameter
    // DapTransactionProcessor may add isNeedSign=false, so we check VALUE not just presence
    return true;
}
