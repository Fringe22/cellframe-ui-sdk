#include "DapTransactionBaseCommand.h"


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

    if(data.contains(Dap::KeysParam::TOKEN_SELL) && !data.contains(Dap::KeysParam::TOKEN_NAME))
    {
        data.insert(Dap::KeysParam::TOKEN_NAME, data.value(Dap::KeysParam::TOKEN_SELL));
    }

    if(QString feeError = checkFeeInfo(data); !feeError.isEmpty())
    {
        return feeError;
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

void DapTransactionBaseCommand::resultObjectUpdate(QJsonObject &resultObject, const QVariantMap &paramsMap)
{
    if(paramsMap.contains(Dap::KeysParam::HASH_QUEUE_KEY))
    {
        resultObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, paramsMap.value(Dap::KeysParam::HASH_QUEUE_KEY).toString());
    }
    if(paramsMap.contains(Dap::KeysParam::WALLET_ADDRESS))
    {
        resultObject.insert(Dap::KeysParam::WALLET_ADDRESS, paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString());
    }
}


