#include "DapTxSharedSignProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_PROCESSOR(DapTxSharedSignProcessor, "DapTxSharedSign")

DapTxSharedSignProcessor::DapTxSharedSignProcessor(QObject *parent)
    : DapTransactionProcessor(parent)
{
}

DapTxSharedSignProcessor::~DapTxSharedSignProcessor()
{
}

/**
 * @brief Specialized validation for unsigned shared funds transactions

 * Base class DapTransactionProcessor::updateTransactionData() validates for LOCAL signing:
 *   - Requires WALLET_NAME in local wallet list
 *   - Adds wallet_path, wallet_address, fee parameters
 * 
 * But DapTxSharedSign uses dap_chain_tx_compose_wallet_shared_without_sign():
 *   - Returns UNSIGNED transaction from remote node
 *   - Does NOT sign locally → no wallet validation needed
 *   - Does NOT use wallet_path/fee parameters → no need to add them
 *   - Accepts certName as alternative → base class doesn't support
 * 
 * This override provides minimal validation (network + wallet/cert for UI display)
 * and avoids false validation failures when wallet doesn't exist locally.
 */
bool DapTxSharedSignProcessor::updateTransactionData(DapDataManager *dataManager)
{
    Q_ASSERT_X(dataManager, "DapTxSharedSignProcessor", "Data manager not found");
    
    // Minimal validation for unsigned transaction:
    // 1. Network must exist (for UI display)
    // 2. walletName OR certName must be provided (for UI display)
    // Note: We don't validate wallet existence because SDK doesn't sign locally
    
    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        QString error = QString("Network is empty");
        QVariant rcvData = getErrorTransaction(m_currentParams, error, 3);
        finishProcess(rcvData);
        return false;
    }

    // Validate network exists
    auto networkManager = dataManager->getNetworkManager();
    Q_ASSERT_X(networkManager, "DapTxSharedSignProcessor", "Network manager not found");

    QStringList netList = networkManager->getNetworkList();
    if(!netList.contains(network))
    {
        QString error = QString("Network %1 not found").arg(network);
        QVariant rcvData = getErrorTransaction(m_currentParams, error, 4);
        finishProcess(rcvData);
        return false;
    }

    // For unsigned transactions, we only need walletName or certName for UI display
    // SDK function dap_chain_tx_compose_wallet_shared_without_sign doesn't use them
    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    QString certName = m_currentParams.value(Dap::KeysParam::CERT_NAME).toString();
    
    if(walletName.isEmpty() && certName.isEmpty())
    {
        QString error = QString("Either wallet name or certificate name must be provided for UI display");
        QVariant rcvData = getErrorTransaction(m_currentParams, error, 2);
        finishProcess(rcvData);
        return false;
    }

    // No need to add wallet_path, wallet_address, or fee
    // SDK function doesn't use these parameters
    return true;
}

QVariantMap DapTxSharedSignProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    QString head = tr("Shared Funds Sign");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    if (!walletName.isEmpty())
    {
        bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));
    }

    QString certName = m_currentParams.value(Dap::KeysParam::CERT_NAME).toString();
    if (!certName.isEmpty())
    {
        bodyArray.append(getBodyObject(CERT_NAME_TEXT, certName));
    }

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    QString txHash = m_currentParams.value(Dap::KeysParam::TX_HASH).toString();
    if (!txHash.isEmpty())
    {
        bodyArray.append(getBodyObject(HASH_TEXT, txHash, "", true));
    }

    formattedInfo.insert(HEAD_KEY, head);
    formattedInfo.insert(BODY_KEY, bodyArray);

    return formattedInfo;
}
