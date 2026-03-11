#include "DapGetWalletHistoryCommand.h"
#include "Helpers/CommandKeys.h"
#include "Response/DapFeeResponse.h"
#include "DapRequestBoundary.h"
#include "DapTransactionQueueController.h"
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapGetWalletHistoryCommand"

DapGetWalletHistoryCommand::DapGetWalletHistoryCommand(const std::string& name)
    : DapGetWalletHistoryCommandBase(name)
{
}

DapJsonValue DapGetWalletHistoryCommand::executeCommand(const DapJsonObject& params)
{
    DapGetWalletHistoryCommandBase::executeCommand(params);
    if(isShuttingDown())
    {
        dapWarning() << "[" << name().c_str() << "] Aborting executeCommand - application is shutting down";
        DapJsonObject errorObj;
        errorObj.insert("error", DapJsonValue("History request aborted - application shutting down"));
        return DapJsonValue(errorObj);
    }

    QVariantMap paramsMap = Dap::toQVariantMap(params);

    QString nodeMode = paramsMap[Dap::KeysParam::NODE_MODE_KEY].toString();
    if(nodeMode.isEmpty())
        nodeMode = QString::fromStdString(Dap::NodeMode::LOCAL_MODE);
    QString walletName = paramsMap[Dap::KeysParam::WALLET_NAME].toString();
    QString networkName = paramsMap[Dap::KeysParam::NETWORK_NAME].toString();
    QString walletAddress = paramsMap[Dap::KeysParam::WALLET_ADDRESS].toString();

    dapInfo() << "Get history for wallet:" << walletName.toStdString().c_str()
              << "address:" << walletAddress.toStdString().c_str()
              << "network:" << networkName.toStdString().c_str();
    QJsonArray txHistory;

    auto netInfo = parseNetCommissionInfo(DapFeeResponse().getFee(Dap::toParamMap(paramsMap)));

    QSet<QString> hashSet;

    if(!walletName.isEmpty())
    {
        QString historyResult = getHistory(networkName, walletName, walletAddress, netInfo, hashSet, txHistory, paramsMap);
        if(!historyResult.isEmpty())
        {
            dapWarning() << "getHistory() Error." << historyResult.toStdString().c_str();
        }

        QString mempoolResult = getMempool(networkName, walletName, walletAddress, "", netInfo, hashSet, txHistory, paramsMap);
        if(!mempoolResult.isEmpty())
        {
            dapWarning() << "getMempool() Error." << mempoolResult.toStdString().c_str();
        }
    }

    QJsonObject resultObject;
    resultObject.insert("history", txHistory);
    resultObject.insert(Dap::JsonKeys::WALLET_NAME, walletName);
    resultObject.insert("walletAddr", walletAddress);
    resultObject.insert(Dap::JsonKeys::NETWORK_NAME, networkName);

    QJsonDocument docResult;
    docResult.setObject(resultObject);
    DapJsonDocument dapDoc = DapJsonDocument::fromJson(docResult.toJson(QJsonDocument::Compact).toStdString());
    return DapJsonValue(dapDoc.object());
}

void DapGetWalletHistoryCommand::mempoolTransactionMoved(const QString& walletAddr, const QString& hash, const QString& ladgerTs)
{
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    if(controller)
    {
        controller->updateInfoTransaction(walletAddr, hash, ladgerTs);
    }
}

void DapGetWalletHistoryCommand::mempoolTransactionFound(const QString& walletAddr, const QString& txHash, const QString& network)
{
    // Add external operation to queue (in-memory only) for:
    // 1. Blocking duplicate transactions
    // 2. Showing "from another device" in DEX UI
    DapTransactionQueueController* controller = DapTransactionQueueController::getTransactionController();
    if(controller)
    {
        controller->addExternalMempoolOperation(walletAddr, txHash, network);
    }
}

void DapGetWalletHistoryCommand::forceStopAllOperations()
{
    dapDebug() << "[" << name().c_str() << "] forceStopAllOperations() called - stopping wallet history command";
    DapGetWalletHistoryCommandBase::forceStopAllOperations();
}
