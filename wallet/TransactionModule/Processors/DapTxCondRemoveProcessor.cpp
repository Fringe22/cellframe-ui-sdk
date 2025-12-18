#include "DapTxCondRemoveProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"

REGISTER_PROCESSOR(DapTxCondRemoveProcessor, "DapTxCondRemove")

DapTxCondRemoveProcessor::DapTxCondRemoveProcessor(QObject *parent)
    : DapTransactionProcessor(parent)
{
}

DapTxCondRemoveProcessor::~DapTxCondRemoveProcessor()
{
}

QVariantMap DapTxCondRemoveProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    // Head for conditional transaction removal
    QString head = tr("Conditional transaction removal");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));

    QString walletAddr = m_currentParams.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(getBodyObject(WALLET_ADDRESS_TEXT, walletAddr, "", true));

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    QString txHash = m_currentParams.value(Dap::KeysParam::TX_HASH).toString();
    if(!txHash.isEmpty())
    {
        bodyArray.append(getBodyObject(HASH_TEXT, txHash, "", true));
    }

    QString srvUid = m_currentParams.value(Dap::KeysParam::SRV_UID).toString();
    if(!srvUid.isEmpty())
    {
        bodyArray.append(getBodyObject(tr("Service UID:"), srvUid));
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
