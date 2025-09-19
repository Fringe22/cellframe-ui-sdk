#include "DapTxSharedRefillProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"

REGISTER_PROCESSOR(DapTxSharedRefillProcessor, "DapSharedRefillCommand", "DapTxSharedRefill")

DapTxSharedRefillProcessor::DapTxSharedRefillProcessor(QObject *parent)
    : DapTransactionProcessor(parent)
{
}

DapTxSharedRefillProcessor::~DapTxSharedRefillProcessor()
{
}

QVariantMap DapTxSharedRefillProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    QString head = tr("Shared Funds Refill");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    QString amount = m_currentParams.value(Dap::KeysParam::AMOUNT).toString();
    QString tokenTicker = m_currentParams.value(Dap::KeysParam::TOKEN_TICKER).toString();
    bodyArray.append(getBodyObject(AMOUNT_TEXT, Dap::Coin(amount).toCoinsString(), tokenTicker));

    QString txHash = m_currentParams.value(Dap::KeysParam::TX_HASH).toString();
    if (!txHash.isEmpty())
    {
        bodyArray.append(getBodyObject(HASH_TEXT, txHash, "", true));
    }

    QString fee = m_currentParams.value(Dap::KeysParam::FEE).toString();
    QString feeNet = m_currentParams.value(Dap::KeysParam::FEE_NET).toString();
    QString tikerNative = m_currentParams.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    if(!fee.isEmpty())bodyArray.append(getBodyObject(FEE_VARIDATOR_TEXT, Dap::Coin(fee).toCoinsString(),tikerNative));
    if(!feeNet.isEmpty() && feeNet != "0.0" && feeNet != "0")bodyArray.append(getBodyObject(FEE_NET_TEXT, Dap::Coin(feeNet).toCoinsString(),tikerNative));

    formattedInfo.insert(HEAD_KEY, head);
    formattedInfo.insert(BODY_KEY, bodyArray);

    return formattedInfo;
}
