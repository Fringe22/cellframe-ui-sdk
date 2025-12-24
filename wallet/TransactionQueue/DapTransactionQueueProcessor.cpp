#include "DapTransactionQueueProcessor.h"
#include <QDebug>
#include "CommandKeys.h"

QMap<QString, void (*)(QJsonObject&, const OperationContext&)>& DapTransactionQueueProcessor::processors()
{
    static QMap<QString, void (*)(QJsonObject&, const OperationContext&)> map;
    return map;
}

static bool initializeProcessors()
{
    auto& map = DapTransactionQueueProcessor::processors();
    
    map["DapXchangeOrderRemove"] = DapTransactionQueueProcessor::processOrderRemove;
    map["DapTxDexOrderRemove"] = DapTransactionQueueProcessor::processOrderRemove;
    map["DapXchangeOrderCreate"] = DapTransactionQueueProcessor::processOrderRemove;
    map["DapTxDexOrderCreate"] = DapTransactionQueueProcessor::processOrderRemove;
    map["DapOrderCreateStakerCommand"] = DapTransactionQueueProcessor::processOrderRemove;
    map["DapTxOrderStaker"] = DapTransactionQueueProcessor::processOrderRemove;

    map["DapSrvStakeDelegateCommand"] = DapTransactionQueueProcessor::processStakeDelegate;
    map["DapTxStakeDelegate"] = DapTransactionQueueProcessor::processStakeDelegate;
    map["DapSrvStakeInvalidate"] = DapTransactionQueueProcessor::processStakeDelegate;
    map["DapTxStakeInvalidate"] = DapTransactionQueueProcessor::processStakeDelegate;

    map["DapSharedHoldCommand"] = DapTransactionQueueProcessor::processSharedHold;
    map["DapTxSharedHold"] = DapTransactionQueueProcessor::processSharedHold;
    map["DapSharedRefillCommand"] = DapTransactionQueueProcessor::processSharedHold;
    map["DapTxSharedRefill"] = DapTransactionQueueProcessor::processSharedHold;
    map["DapSharedTakeCommand"] = DapTransactionQueueProcessor::processSharedTake;
    map["DapTxSharedTake"] = DapTransactionQueueProcessor::processSharedTake;

    qDebug() << "[Queue] [DapTransactionQueueProcessor] Default processors initialized";
    return true;
}

static bool s_processorsInitialized = initializeProcessors();

void DapTransactionQueueProcessor::process(QJsonObject& obj, const OperationContext& ctx)
{
    auto& map = processors();
    if(map.contains(ctx.commandName))
        map[ctx.commandName](obj, ctx);
}

void DapTransactionQueueProcessor::processOrderRemove(QJsonObject& obj, const OperationContext& ctx)
{
    QString tokenSell = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_SELL).toString();
    obj.insert("token", tokenSell);
}

void DapTransactionQueueProcessor::processStakeDelegate(QJsonObject &obj, const OperationContext& ctx)
{
    // Get native ticker from context (service data)
    QString tikerNative = ctx.nativeTicker;
    if(!tikerNative.isEmpty()) obj.insert("token", QString("m%1").arg(tikerNative));
}

void DapTransactionQueueProcessor::processSharedHold(QJsonObject &obj, const OperationContext& ctx)
{
    QString token = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_TICKER).toString();
    obj.insert("token", token);
    obj.insert("address", "account");
}

void DapTransactionQueueProcessor::processSharedTake(QJsonObject &obj, const OperationContext& ctx)
{
    QString token = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_TICKER).toString();
    obj.insert("token", token);
    obj.insert("wallet_name", "account");
}
