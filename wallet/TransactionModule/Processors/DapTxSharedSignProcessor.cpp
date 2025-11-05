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

// Override: minimal validation for unsigned transactions (no local wallet check, no extra params)
bool DapTxSharedSignProcessor::updateTransactionData(DapDataManager *dataManager)
{
    Q_ASSERT_X(dataManager, "DapTxSharedSignProcessor", "Data manager not found");
    
    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    if(network.isEmpty())
    {
        QString error = QString("Network is empty");
        QVariant rcvData = getErrorTransaction(m_currentParams, error, 3);
        finishProcess(rcvData);
        return false;
    }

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

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    QString certName = m_currentParams.value(Dap::KeysParam::CERT_NAME).toString();
    
    if(walletName.isEmpty() && certName.isEmpty())
    {
        QString error = QString("Either wallet name or certificate name must be provided for UI display");
        QVariant rcvData = getErrorTransaction(m_currentParams, error, 2);
        finishProcess(rcvData);
        return false;
    }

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
