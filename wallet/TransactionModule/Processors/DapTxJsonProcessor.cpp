#include "DapTxJsonProcessor.h"
#include "../DapTransactionProcessorFactory.h"
#include "DapCoin.h"

REGISTER_PROCESSOR(DapTxJsonProcessor, "DapCreateJsonTransactionCommand", "DapTxJson")

DapTxJsonProcessor::DapTxJsonProcessor(QObject* parent)
    : DapTransactionProcessor(parent)
{
}

DapTxJsonProcessor::~DapTxJsonProcessor()
{
}

QVariantMap DapTxJsonProcessor::formatTransactionInfo()
{
    QVariantMap formattedInfo;

    QJsonArray bodyArray;

    // Head for JSON transaction
    QString head = tr("JSON transaction creation");

    QString walletName = m_currentParams.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(getBodyObject(WALLET_NAME_TEXT, walletName));

    QString walletAddr = m_currentParams.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(getBodyObject(WALLET_ADDRESS_TEXT, walletAddr, "", true));

    QString network = m_currentParams.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(getBodyObject(NETWORK_TEXT, network));

    if(m_currentParams.contains(Dap::KeysParam::ADDRESSES_TO))
    {
        QStringList addrToList = m_currentParams.value(Dap::KeysParam::ADDRESSES_TO).toStringList();
        QStringList ammountList = m_currentParams.value(Dap::KeysParam::AMOUNT_LIST).toStringList();
        QString tiker = m_currentParams.value(Dap::KeysParam::TOKEN_NAME).toString();
        if(addrToList.size() == ammountList.size())
        {
            int size = addrToList.size();
            for(int i = 0; i < size; i++)
            {
                bodyArray.append(getBodyObject(SEND_TO_TEXT, addrToList[i], "", true));

                bodyArray.append(getBodyObject(AMOUNT_TEXT, Dap::Coin(ammountList[i]).toCoinsString(),tiker));
            }
        }
    }

    if(m_currentParams.contains(Dap::KeysParam::TSD_ARRAY))
    {
        QJsonArray tsdArray = m_currentParams.value(Dap::KeysParam::TSD_ARRAY).toJsonArray();
        for(const auto& itemValue: std::as_const(tsdArray))
        {
            QJsonObject item = itemValue.toObject();
            QString data = item.value("data").toString();
            if(data == "BRIDGE")
            {
                head += "(BRIDGE)";
                break;
            }
        }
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
