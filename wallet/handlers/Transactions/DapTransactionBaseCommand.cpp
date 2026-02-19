#include "DapTransactionBaseCommand.h"
#include "Helpers/CommandKeys.h"
#include <DapJsonCpp/DapJsonDocument.h>
#include <DapLogCpp/DapLog.h>

#define LOG_TAG "DapTransactionBaseCommand"

DapTransactionBaseCommand::DapTransactionBaseCommand(const std::string& name)
    : DapAbstractCommand(name)
{
}

std::string DapTransactionBaseCommand::checkParams(DapJsonObject& data)
{
    if(!data.contains(Dap::KeysParam::NETWORK_NAME))
    {
        return "The network is not specified.";
    }
    std::string network = data.value(Dap::KeysParam::NETWORK_NAME).toString();

    // Add nodeUrl to data for nested Response calls (from operationContext)
    if(!data.contains(Dap::KeysParam::NODE_URL) && !nodeUrl().empty())
    {
        data.insert(Dap::KeysParam::NODE_URL, DapJsonValue(nodeUrl()));
    }

    if(data.contains(Dap::KeysParam::TOKEN_SELL) && !data.contains(Dap::KeysParam::TOKEN_NAME))
    {
        data.insert(Dap::KeysParam::TOKEN_NAME, data.value(Dap::KeysParam::TOKEN_SELL));
    }

    std::string feeError = checkFeeInfo(data);
    if(!feeError.empty())
    {
        return feeError;
    }

    if(data.contains(Dap::KeysParam::TOKEN_NAME) && !data.contains(Dap::KeysParam::TOKEN_TICKER))
    {
        data.insert(Dap::KeysParam::TOKEN_TICKER, data.value(Dap::KeysParam::TOKEN_NAME));
    }

    // For bridge transactions: if TOKEN_TICKER is not set, use TOKEN_IN or TOKEN_NATIVE
    if(!data.contains(Dap::KeysParam::TOKEN_TICKER))
    {
        if(data.contains(Dap::KeysParam::TOKEN_IN))
        {
            data.insert(Dap::KeysParam::TOKEN_TICKER, data.value(Dap::KeysParam::TOKEN_IN));
        }
        else if(data.contains(Dap::KeysParam::TOKEN_NATIVE))
        {
            data.insert(Dap::KeysParam::TOKEN_TICKER, data.value(Dap::KeysParam::TOKEN_NATIVE));
        }
    }
    if(data.contains(Dap::KeysParam::ADDR))
    {
        data.insert(Dap::KeysParam::ADDR_TO, data.value(Dap::KeysParam::ADDR));
    }
    return "";
}

void DapTransactionBaseCommand::resultObjectUpdate(DapJsonObject& resultObject, const DapJsonObject& paramsMap)
{
    resultObjectUpdate(resultObject, operationContext(), paramsMap);
}

void DapTransactionBaseCommand::resultObjectUpdate(DapJsonObject& resultObject,
                                                   const OperationContext& ctx,
                                                   const DapJsonObject& paramsMap)
{
    // Prefer operation context, fallback to params for backward compatibility
    std::string queueHash = ctx.queueHash;
    if(queueHash.empty())
    {
        queueHash = paramsMap.value(Dap::KeysParam::HASH_QUEUE_KEY).toString();
    }

    std::string walletAddress = ctx.walletAddress;
    if(walletAddress.empty())
    {
        walletAddress = paramsMap.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    }

    // Add to result object
    if(!queueHash.empty())
    {
        resultObject.insert(Dap::KeysParam::HASH_QUEUE_KEY, DapJsonValue(queueHash));
    }
    if(!walletAddress.empty())
    {
        resultObject.insert(Dap::KeysParam::WALLET_ADDRESS, DapJsonValue(walletAddress));
    }
}

void DapTransactionBaseCommand::forceStopAllOperations()
{
    dapDebug() << "[" << name() << "] forceStopAllOperations() called - stopping transaction operation";

    m_shuttingDown = true;
}
