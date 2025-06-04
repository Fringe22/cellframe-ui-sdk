#include "DapTxStakeLockProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"

REGISTER_PROCESSOR(DapTxStakeLockProcessor, "DapStakeLockHoldCommand", "DapTxStakeLock")

DapTxStakeLockProcessor::DapTxStakeLockProcessor(QObject* parent)
    : DapTransactionProcessor(parent)
{
}

DapTxStakeLockProcessor::~DapTxStakeLockProcessor()
{
}

QVariantMap DapTxStakeLockProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    // Head for stake lock transaction
    QString head = tr("Stake lock transaction.");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));

    QString walletAddr = m_currentParams.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(getBodyObject(WALLET_ADDRESS_TEXT, walletAddr, "", true));

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    QString amount = m_currentParams.value(Dap::KeysParam::AMOUNT).toString();
    QString tiker = m_currentParams.value(Dap::KeysParam::TOKEN_NAME).toString();
    bodyArray.append(getBodyObject(AMOUNT_TEXT, Dap::Coin(amount).toCoinsString(),tiker));

    QString time = m_currentParams.value(Dap::KeysParam::TIME_STAKING).toString();
    bodyArray.append(getBodyObject("Time staking:", time));

    QString reinvest = m_currentParams.value(Dap::KeysParam::REINVEST).toString();
    bodyArray.append(getBodyObject("Reinvest:", reinvest));

    QString fee = m_currentParams.value(Dap::KeysParam::FEE).toString();
    QString feeNet = m_currentParams.value(Dap::KeysParam::FEE_NET).toString();
    QString tikerNative = m_currentParams.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    if(!fee.isEmpty())bodyArray.append(getBodyObject(FEE_VARIDATOR_TEXT, Dap::Coin(fee).toCoinsString(),tikerNative));
    if(!feeNet.isEmpty())bodyArray.append(getBodyObject(FEE_NET_TEXT, Dap::Coin(feeNet).toCoinsString(),tikerNative));

    QString netAddr = m_currentParams.value(Dap::KeysParam::FEE_NET_ADDR).toString();
    if(!netAddr.isEmpty())bodyArray.append(getBodyObject(FEE_NETWORK_ADDRESS_TEXT, netAddr,"", true));

    formattedInfo.insert(HEAD_KEY, head);
    formattedInfo.insert(BODY_KEY, bodyArray);

    return formattedInfo;
} 
