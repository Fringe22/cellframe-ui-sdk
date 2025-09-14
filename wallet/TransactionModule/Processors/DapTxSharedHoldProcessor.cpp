#include "DapTxSharedHoldProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"

REGISTER_PROCESSOR(DapTxSharedHoldProcessor, "DapSharedHoldCommand", "DapTxSharedHold")

DapTxSharedHoldProcessor::DapTxSharedHoldProcessor(QObject *parent)
    : DapTransactionProcessor(parent)
{
}

DapTxSharedHoldProcessor::~DapTxSharedHoldProcessor()
{
}

QVariantMap DapTxSharedHoldProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    QString head = tr("Shared Funds Hold");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    QString tokenTicker = m_currentParams.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString amount = m_currentParams.value(Dap::KeysParam::AMOUNT).toString();
    bodyArray.append(getBodyObject(AMOUNT_TEXT, Dap::Coin(amount).toCoinsString(), tokenTicker));

    QString signsMinimum = m_currentParams.value(Dap::KeysParam::SIGNS_MINIMUM).toString();
    if (!signsMinimum.isEmpty())
    {
        bodyArray.append(getBodyObject(tr("Signs minimum:"), signsMinimum));
    }

    QString pkeyHashes = m_currentParams.value(Dap::KeysParam::PKEY_HASHES).toString();
    if (!pkeyHashes.isEmpty())
    {
        if(pkeyHashes.contains(','))
        {
            bodyArray.append(getBodyObject(tr("pKey hashes:"),  pkeyHashes.split(','), "", true));
        }
        else
        {
            bodyArray.append(getBodyObject(tr("pKey hashes:"),  pkeyHashes, "", true));
        }

    }

    QString tag = m_currentParams.value(Dap::KeysParam::TAG).toString();
    if (!tag.isEmpty())
    {
        bodyArray.append(getBodyObject(tr("Tag:"), tag));
    }

    QString fee = m_currentParams.value(Dap::KeysParam::FEE).toString();
    QString feeNet = m_currentParams.value(Dap::KeysParam::FEE_NET).toString();
    QString tikerNative = m_currentParams.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    if(!fee.isEmpty())bodyArray.append(getBodyObject(FEE_VARIDATOR_TEXT, Dap::Coin(fee).toCoinsString(),tikerNative));
    if(!feeNet.isEmpty() && feeNet != "0.0" && feeNet != "0") bodyArray.append(getBodyObject(FEE_NET_TEXT, Dap::Coin(feeNet).toCoinsString(),tikerNative));

    formattedInfo.insert(HEAD_KEY, head);
    formattedInfo.insert(BODY_KEY, bodyArray);

    return formattedInfo;
}
