#include "DapTransactionQueueProcessor.h"
#include <QDebug>
#include "CommandKeys.h"

QMap<QString, void (*)(QJsonObject&, const QVariantMap&)>& DapTransactionQueueProcessor::processors()
{
    static QMap<QString, void (*)(QJsonObject&, const QVariantMap&)> map;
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

    // SrvDex (DEX v2) transaction commands
    map["DapTxSrvDexOrderCreate"] = DapTransactionQueueProcessor::processSrvDexOrder;
    map["DapTxSrvDexOrderRemove"] = DapTransactionQueueProcessor::processSrvDexOrder;
    map["DapTxSrvDexOrderUpdate"] = DapTransactionQueueProcessor::processSrvDexOrder;
    map["DapTxSrvDexPurchase"] = DapTransactionQueueProcessor::processSrvDexPurchase;
    map["DapTxSrvDexPurchaseMulti"] = DapTransactionQueueProcessor::processSrvDexPurchase;
    map["DapTxSrvDexPurchaseAuto"] = DapTransactionQueueProcessor::processSrvDexPurchase;
    map["DapTxSrvDexCancelAll"] = DapTransactionQueueProcessor::processSrvDexOrder;
    map["DapTxSrvDexMigrate"] = DapTransactionQueueProcessor::processSrvDexOrder;
    map["DapXchangeOrderRemoveTempCommand"] = DapTransactionQueueProcessor::processSrvDexOrder;

    qDebug() << "[Queue] [DapTransactionQueueProcessor] Default processors initialized";
    return true;
}

static bool s_processorsInitialized = initializeProcessors();

void DapTransactionQueueProcessor::process(QJsonObject& obj, const QVariantMap& params, const QString& command)
{
    auto& map = processors();
    if(map.contains(command))
        map[command](obj, params);
}

void DapTransactionQueueProcessor::processOrderRemove(QJsonObject& obj, const QVariantMap& params)
{
    QString tokenSell = params.value(Dap::KeysParam::TOKEN_SELL).toString();
    obj.insert("token", tokenSell);
}

void DapTransactionQueueProcessor::processStakeDelegate(QJsonObject &obj, const QVariantMap &params)
{
    QString tikerNative = params.value(Dap::KeysParam::TOKEN_NATIVE).toString();
    if(!tikerNative.isEmpty()) obj.insert("token", QString("m%1").arg(tikerNative));
}

void DapTransactionQueueProcessor::processSharedHold(QJsonObject &obj, const QVariantMap &params)
{
    QString token = params.value(Dap::KeysParam::TOKEN_TICKER).toString();
    obj.insert("token", token);
    obj.insert("address", "account");
}

void DapTransactionQueueProcessor::processSharedTake(QJsonObject &obj, const QVariantMap &params)
{
    QString token = params.value(Dap::KeysParam::TOKEN_TICKER).toString();
    obj.insert("token", token);
    obj.insert("wallet_name", "account");
}

void DapTransactionQueueProcessor::processSrvDexOrder(QJsonObject &obj, const QVariantMap &params)
{
    // For order operations: use TOKEN_SELL if available, otherwise TOKEN_BUY
    QString tokenSell = params.value(Dap::KeysParam::TOKEN_SELL).toString();
    if (!tokenSell.isEmpty())
    {
        obj.insert("token", tokenSell);
    }
    else
    {
        QString tokenBuy = params.value(Dap::KeysParam::TOKEN_BUY).toString();
        if (!tokenBuy.isEmpty())
        {
            obj.insert("token", tokenBuy);
        }
    }

    // Set value from VALUE key (DEX uses VALUE, not AMOUNT)
    QString value = params.value(Dap::KeysParam::VALUE).toString();
    if (!value.isEmpty())
    {
        obj.insert("value", value);
    }
    
    // Add order hash for tracking if available
    QString orderHash = params.value(Dap::KeysParam::ORDER_HASH).toString();
    if (!orderHash.isEmpty())
    {
        obj.insert("order_hash", orderHash);
    }
}

void DapTransactionQueueProcessor::processSrvDexPurchase(QJsonObject &obj, const QVariantMap &params)
{
    // For purchase operations: use TOKEN_SELL for what user is spending
    QString tokenSell = params.value(Dap::KeysParam::TOKEN_SELL).toString();
    if (!tokenSell.isEmpty())
    {
        obj.insert("token", tokenSell);
    }

    // Set value from VALUE key (DEX uses VALUE, not AMOUNT)
    QString value = params.value(Dap::KeysParam::VALUE).toString();
    if (!value.isEmpty())
    {
        obj.insert("value", value);
    }
    
    // Add order hash for single order purchase
    QString orderHash = params.value(Dap::KeysParam::ORDER_HASH).toString();
    if (!orderHash.isEmpty())
    {
        obj.insert("order_hash", orderHash);
    }
    
    // Add orders list for multi-order purchase
    QString orders = params.value(Dap::KeysParam::ORDERS).toString();
    if (!orders.isEmpty())
    {
        obj.insert("orders", orders);
    }
}
