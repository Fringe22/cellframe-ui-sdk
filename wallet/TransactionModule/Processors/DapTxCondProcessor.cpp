#include "DapTxCondProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"

REGISTER_PROCESSOR(DapTxCondProcessor, "DapTxCond")

DapTxCondProcessor::DapTxCondProcessor(QObject* parent)
    : DapTransactionProcessor(parent)
{
}

DapTxCondProcessor::~DapTxCondProcessor()
{
}

QVariantMap DapTxCondProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    // Head for conditional transaction
    QString head = tr("Conditional transaction creation");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));

    QString walletAddr = m_currentParams.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(getBodyObject(WALLET_ADDRESS_TEXT, walletAddr, "", true));

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    QString amount = m_currentParams.value(Dap::KeysParam::AMOUNT).toString();
    QString tiker = m_currentParams.value(Dap::KeysParam::TOKEN_NAME).toString();
    bodyArray.append(getBodyObject(AMOUNT_TEXT, Dap::Coin(amount).toCoinsString(),tiker));

    if(QString certName = m_currentParams.value(Dap::KeysParam::CERT_NAME).toString(); 
        !certName.isEmpty())
    {
        bodyArray.append(getBodyObject(CERT_NAME_TEXT, certName));
    }

    if(QString pKeyHash = m_currentParams.value(Dap::KeysParam::PKEY_HASH).toString();
        !pKeyHash.isEmpty())
    {
        bodyArray.append(getBodyObject(PUB_KEY_TEXT, pKeyHash, "", true));
    }
    QString fee = m_currentParams.value(Dap::KeysParam::FEE).toString();
    QString feeNet = m_currentParams.value(Dap::KeysParam::FEE_NET).toString();
    QString tikerNative = m_currentParams.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    if(!fee.isEmpty())bodyArray.append(getBodyObject(FEE_VARIDATOR_TEXT, Dap::Coin(fee).toCoinsString(),tikerNative));
    if(!feeNet.isEmpty())bodyArray.append(getBodyObject(FEE_NET_TEXT, Dap::Coin(feeNet).toCoinsString(),tikerNative));

    formattedInfo.insert(HEAD_KEY, head);
    formattedInfo.insert(BODY_KEY, bodyArray);

    return formattedInfo;
} 
