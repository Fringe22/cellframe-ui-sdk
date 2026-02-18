#include "DapTransactionBaseCommand.h"


DapTransactionBaseCommand::DapTransactionBaseCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QString DapTransactionBaseCommand::checkParams(QVariantMap &data)
{
    if(!data.contains(Dap::KeysParam::NETWORK_NAME))
    {
        return "The network is not specified.";
    }
    QString network = data.value(Dap::KeysParam::NETWORK_NAME).toString();
    
    // Add nodeUrl to data for nested Response calls (from operationContext)
    if(!data.contains(Dap::KeysParam::NODE_URL) && !nodeUrl().isEmpty())
    {
        data.insert(Dap::KeysParam::NODE_URL, nodeUrl());
    }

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
    
    // For bridge transactions: if TOKEN_TICKER is not set, use TOKEN_IN or TOKEN_NATIVE
    if(!data.contains(Dap::KeysParam::TOKEN_TICKER))
    {
        if(data.contains(Dap::KeysParam::TOKEN_IN))
        {
            data.insert(Dap::KeysParam::TOKEN_TICKER, data.value(Dap::KeysParam::TOKEN_IN).toString());
        }
        else if(data.contains(Dap::KeysParam::TOKEN_NATIVE))
        {
            data.insert(Dap::KeysParam::TOKEN_TICKER, data.value(Dap::KeysParam::TOKEN_NATIVE).toString());
        }
    }
    if(data.contains(Dap::KeysParam::ADDR))
    {
        data.insert(Dap::KeysParam::ADDR_TO, data.value(Dap::KeysParam::ADDR).toString());
    }
    return "";
}

void DapTransactionBaseCommand::resultObjectUpdate(QJsonObject &resultObject, const QVariantMap &paramsMap)
{
    // Delegate to static version with this command's context
    resultObjectUpdate(resultObject, operationContext(), paramsMap);
}

void DapTransactionBaseCommand::resultObjectUpdate(QJsonObject &resultObject, 
                                                   const OperationContext& ctx,
                                                   const QVariantMap &paramsMap)
{
    // Prefer operation context, fallback to params for backward compatibility
    QString queueHash = QString::fromStdString(ctx.queueHash);
    if(queueHash.isEmpty()) {
        queueHash = paramsMap.value(Dap::KeysParam::HASH_QUEUE_KEY).toString();
    }
    
    QString walletAddress = QString::fromStdString(ctx.walletAddress);
    if(walletAddress.isEmpty()) {
        walletAddress = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    }
    
    // Add to result object
    if (!queueHash.isEmpty()) {
        resultObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, queueHash);
    }
    if (!walletAddress.isEmpty()) {
        resultObject.insert(Dap::KeysParam::WALLET_ADDRESS, walletAddress);
    }
}

void DapTransactionBaseCommand::forceStopAllOperations()
{
    qDebug() << "[" << getName() << "] forceStopAllOperations() called - stopping transaction operation";
    
    // Set shutdown flag to prevent new operations
    m_shuttingDown = true;
    
    // Note: Transaction commands typically make HTTP requests to node through CellframeNodeHttpClient
    // The actual timeout handling is done at the HTTP client level
    // Child classes should check isShuttingDown() before starting any operations
}


