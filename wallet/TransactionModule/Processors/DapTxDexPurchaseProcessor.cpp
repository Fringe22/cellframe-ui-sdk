#include "DapTxDexPurchaseProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"

REGISTER_PROCESSOR(DapTxDexPurchaseProcessor, "DapXchangeOrderPurchase", "DapTxDexPurchase")

DapTxDexPurchaseProcessor::DapTxDexPurchaseProcessor(QObject* parent)
    : DapTransactionProcessor(parent)
{
}

DapTxDexPurchaseProcessor::~DapTxDexPurchaseProcessor()
{
}

QVariantMap DapTxDexPurchaseProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    // Head for DEX purchase transaction
    QString head = tr("DEX order purchase transaction.");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));

    QString walletAddr = m_currentParams.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(getBodyObject(WALLET_ADDRESS_TEXT, walletAddr, "", true));

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    QString hash = m_currentParams.value(Dap::KeysParam::TX_HASH).toString();
    bodyArray.append(getBodyObject(HASH_TEXT, hash, "", true));

    QString tokenSell = m_currentParams.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy = m_currentParams.value(Dap::KeysParam::TOKEN_BUY).toString();
    if(!tokenSell.isEmpty() && !tokenBuy.isEmpty())
    {
        bodyArray.append(getBodyObject(PAIR_TEXT, tokenSell + "/" + tokenBuy));
    }

    QString amount = m_currentParams.value(Dap::KeysParam::AMOUNT).toString();
    bodyArray.append(getBodyObject(AMOUNT_TEXT, Dap::Coin(amount).toCoinsString(), tokenSell));

    QString rate = m_currentParams.value(Dap::KeysParam::RATE).toString();
    if(!rate.isEmpty())
    {
        bodyArray.append(getBodyObject(RATE_TEXT, rate));
    }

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
