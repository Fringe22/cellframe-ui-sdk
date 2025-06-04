#include "DapTxOrderStakerProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"

REGISTER_PROCESSOR(DapTxOrderStakerProcessor, "DapOrderCreateStakerCommand", "DapTxOrderStaker")

DapTxOrderStakerProcessor::DapTxOrderStakerProcessor(QObject* parent)
    : DapTransactionProcessor(parent)
{
}

DapTxOrderStakerProcessor::~DapTxOrderStakerProcessor()
{
}

QVariantMap DapTxOrderStakerProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    // Head for staker order creation
    QString head = tr("Staker order creation transaction.");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));

    QString walletAddr = m_currentParams.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(getBodyObject(WALLET_ADDRESS_TEXT, walletAddr, "", true));

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    QString tikerNative = m_currentParams.value(Dap::KeysParam::TOKEN_NATIVE).toString();

    QString amount = m_currentParams.value(Dap::KeysParam::AMOUNT).toString();
    bodyArray.append(getBodyObject(AMOUNT_TEXT, Dap::Coin(amount).toCoinsString(), tikerNative));

    QString tax = m_currentParams.value(Dap::KeysParam::TAX).toString();
    bodyArray.append(getBodyObject("Tax:", tax));

    QString fee = m_currentParams.value(Dap::KeysParam::FEE).toString();
    QString feeNet = m_currentParams.value(Dap::KeysParam::FEE_NET).toString();

    if(!fee.isEmpty())bodyArray.append(getBodyObject(FEE_VARIDATOR_TEXT, Dap::Coin(fee).toCoinsString(),tikerNative));
    if(!feeNet.isEmpty())bodyArray.append(getBodyObject(FEE_NET_TEXT, Dap::Coin(feeNet).toCoinsString(),tikerNative));

    QString netAddr = m_currentParams.value(Dap::KeysParam::FEE_NET_ADDR).toString();
    if(!netAddr.isEmpty())bodyArray.append(getBodyObject(FEE_NETWORK_ADDRESS_TEXT, netAddr,"", true));

    formattedInfo.insert(HEAD_KEY, head);
    formattedInfo.insert(BODY_KEY, bodyArray);

    return formattedInfo;
} 
