#include "DapTxSharedTakeProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"

REGISTER_PROCESSOR(DapTxSharedTakeProcessor, "DapSharedTakeCommand", "DapTxSharedTake")

DapTxSharedTakeProcessor::DapTxSharedTakeProcessor(QObject *parent)
    : DapTransactionProcessor(parent)
{
}

DapTxSharedTakeProcessor::~DapTxSharedTakeProcessor()
{
}

QVariantMap DapTxSharedTakeProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    QString head = tr("Shared Funds Take");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    QString txHash = m_currentParams.value(Dap::KeysParam::TX_HASH).toString();
    if (!txHash.isEmpty())
    {
        bodyArray.append(getBodyObject(HASH_TEXT, txHash, "", true));
    }

    QString tokenTicker = m_currentParams.value(Dap::KeysParam::TOKEN_TICKER).toString();
    QString toAddr = m_currentParams.value(Dap::KeysParam::ADDR).toString();
    QString amount = m_currentParams.value(Dap::KeysParam::AMOUNT).toString();

    QStringList addresses = toAddr.split(",", Qt::SkipEmptyParts);
    if (addresses.length() > 1)
    {
        QStringList amounts = amount.split(",", Qt::SkipEmptyParts);
        if (amounts.length() == addresses.length())
        {
            int length = addresses.length();
            for (int i = 0; i < length; i++)
            {
                bodyArray.append(getBodyObject(SEND_TO_TEXT, addresses[i], "", true));
                bodyArray.append(getBodyObject(AMOUNT_TEXT, Dap::Coin(amounts[i]).toCoinsString(), tokenTicker));
            }
        }
    }
    else if (!toAddr.isEmpty())
    {
        bodyArray.append(getBodyObject(SEND_TO_TEXT, toAddr, "", true));
        bodyArray.append(getBodyObject(AMOUNT_TEXT, Dap::Coin(amount).toCoinsString(), tokenTicker));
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
