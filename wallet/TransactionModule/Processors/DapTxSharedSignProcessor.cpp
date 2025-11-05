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
