#include "DapTransactionBaseCommand.h"
#include "DapExpConvert.h"

DapTransactionBaseCommand::DapTransactionBaseCommand(const QString &asServicename, QObject *parent, const QString &asCliPath)
    : DapAbstractCommand(asServicename, parent, asCliPath)
{
}

QString DapTransactionBaseCommand::checkParams(QVariantMap &data)
{
    if(!data.contains(Dap::KeysParam::NETWORK_NAME))
    {
        return "The network is not specified.";
    }
    QString network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString modeNode = DapCommandList::getNodeMode(data);
    if(data.contains(Dap::KeysParam::TOKEN_SELL) && !data.contains(Dap::KeysParam::TOKEN_NAME))
    {
        data.insert(Dap::KeysParam::TOKEN_NAME, data.value(Dap::KeysParam::TOKEN_SELL));
    }

    if(!data.contains(Dap::KeysParam::FEE) || !data.contains(Dap::KeysParam::FEE_NET_ADDR))
    {
        auto fee = cmdList->getFee(network, modeNode);
        QString feeVal, feeDatoshi;
        if(!fee.validatorFeeList["median"].datoshi.isEmpty())
        {
            if(!data.contains(Dap::KeysParam::FEE))
            {
                feeDatoshi = fee.validatorFeeList["median"].datoshi;
                feeVal = fee.validatorFeeList["median"].coin;
            }
            else
            {
                QString fee = data.value(Dap::KeysParam::FEE).toString();
                if(DapExpConvert::isExp(fee))
                {
                    feeVal = DapExpConvert::expToFixed(fee);
                }
                else if(DapExpConvert::isDatoshi(fee))
                {
                    feeDatoshi = fee;
                    feeVal = DapExpConvert::datoshiToCoins(feeDatoshi);
                }
                else
                {
                    feeVal = fee;
                    feeDatoshi = DapExpConvert::coinsToDatoshi(fee);
                }
            }
            data.insert(Dap::KeysParam::FEE_DATOSHI,     feeDatoshi);
            data.insert(Dap::KeysParam::FEE,             feeVal);
            data.insert(Dap::KeysParam::FEE_NET,         fee.netCoins);
            data.insert(Dap::KeysParam::FEE_NET_DATOSHI, fee.netDatoshi);
            data.insert(Dap::KeysParam::FEE_NET_ADDR,    fee.netAddr);
            data.insert(Dap::KeysParam::TOKEN_NATIVE,    fee.valTicker);
        }
        else if(!data.contains(Dap::KeysParam::FEE))
        {
            return "There is no information about the validator's commission";
        }
    }

    if(data.contains(Dap::KeysParam::TOKEN_NAME) && !data.contains(Dap::KeysParam::TOKEN_TICKER))
    {
        data.insert(Dap::KeysParam::TOKEN_TICKER, data.value(Dap::KeysParam::TOKEN_NAME).toString());
    }
    if(data.contains(Dap::KeysParam::ADDR))
    {
        data.insert(Dap::KeysParam::ADDR_TO, data.value(Dap::KeysParam::ADDR).toString());
    }
    return "";
}


