#include "DapTxCondRefillProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"

REGISTER_PROCESSOR(DapTxCondRefillProcessor, "DapTxCondRefill")

DapTxCondRefillProcessor::DapTxCondRefillProcessor(QObject *parent)
    : DapTransactionProcessor(parent)
{
}

DapTxCondRefillProcessor::~DapTxCondRefillProcessor()
{
}

QVariantMap DapTxCondRefillProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    // Head for conditional transaction refill
    QString head = tr("Conditional transaction refill");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));

    QString walletAddr = m_currentParams.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(getBodyObject(WALLET_ADDRESS_TEXT, walletAddr, "", true));

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    QString amount = m_currentParams.value(Dap::KeysParam::AMOUNT).toString();
    QString tokenTicker = m_currentParams.value(Dap::KeysParam::TOKEN_TICKER).toString();
    bodyArray.append(getBodyObject(AMOUNT_TEXT, Dap::Coin(amount).toCoinsString(), tokenTicker));

    QString txHash = m_currentParams.value(Dap::KeysParam::TX_HASH).toString();
    if(!txHash.isEmpty())
    {
        bodyArray.append(getBodyObject(HASH_TEXT, txHash, "", true));
    }

    QString fee = m_currentParams.value(Dap::KeysParam::FEE).toString();
    QString feeNet = m_currentParams.value(Dap::KeysParam::FEE_NET).toString();
    QString tikerNative = m_currentParams.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    if(!fee.isEmpty())bodyArray.append(getBodyObject(FEE_VARIDATOR_TEXT, Dap::Coin(fee).toCoinsString(), tikerNative));
    if(!feeNet.isEmpty() && feeNet != "0.0" && feeNet != "0")bodyArray.append(getBodyObject(FEE_NET_TEXT, Dap::Coin(feeNet).toCoinsString(), tikerNative));

    formattedInfo.insert(HEAD_KEY, head);
    formattedInfo.insert(BODY_KEY, bodyArray);

    return formattedInfo;
}
