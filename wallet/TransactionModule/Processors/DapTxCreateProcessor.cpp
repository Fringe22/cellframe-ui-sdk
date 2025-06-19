#include "DapTxCreateProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"

REGISTER_PROCESSOR(DapTxCreateProcessor, "DapCreateTransactionCommand", "DapTxCreate")

DapTxCreateProcessor::DapTxCreateProcessor(QObject* parent)
    : DapTransactionProcessor(parent)
{
}

DapTxCreateProcessor::~DapTxCreateProcessor()
{
}

QVariantMap DapTxCreateProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    QString head = tr("Transfer of tokens to another wallet");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));

    QString walletAddr = m_currentParams.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(getBodyObject(WALLET_ADDRESS_TEXT, walletAddr, "", true));

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    QString addrTo = m_currentParams.value(Dap::KeysParam::ADDR).toString();
    if(addrTo.isEmpty())
    {
        QJsonArray addrArray = m_currentParams.value(Dap::KeysParam::ADDRESSES_TO).toJsonArray();
        if(!addrArray.isEmpty())
        {
            addrTo = addrArray.first().toString();
        }
    }
    bodyArray.append(getBodyObject(SEND_TO_TEXT, addrTo, "", true));

    QString amount = m_currentParams.value(Dap::KeysParam::AMOUNT).toString();
    if(amount.isEmpty())
    {
        QJsonArray amountArray = m_currentParams.value(Dap::KeysParam::AMOUNT_LIST).toJsonArray();
        if(!amountArray.isEmpty())
        {
            amount = amountArray.first().toString();
        }
    }
    QString tiker = m_currentParams.value(Dap::KeysParam::TOKEN_NAME).toString();
    bodyArray.append(getBodyObject(AMOUNT_TEXT, Dap::Coin(amount).toCoinsString(),tiker));

    if(addrTo == "null")
    {
        head = tr("Burning of tokens.");
    }

    if(m_currentParams.contains(Dap::KeysParam::TSD_ARRAY))
    {
        head = tr("Bridge transaction or other custom transactions.");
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
