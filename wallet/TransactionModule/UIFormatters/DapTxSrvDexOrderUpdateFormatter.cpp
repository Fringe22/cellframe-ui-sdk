/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxSrvDexOrderUpdateFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxSrvDexOrderUpdateFormatter, "DapTxSrvDexOrderUpdate")

DapTxSrvDexOrderUpdateFormatter::DapTxSrvDexOrderUpdateFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxSrvDexOrderUpdateFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX v2 order update");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString orderHash = paramQ(params, Dap::KeysParam::ORDER_HASH);
    if (!orderHash.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Order:"), orderHash, QString(), true));
    }
    
    QString value = paramQ(params, Dap::KeysParam::VALUE);
    if (!value.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("New value:"), QString::fromStdString(Dap::Coin(value.toStdString()).toCoinsString())));
    }
    
    QString fee = paramQ(params, Dap::KeysParam::FEE);
    QString nativeTicker = QString::fromStdString(ctx.nativeTicker);
    if (!fee.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Validator fee:"), QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString()), nativeTicker));
    }
    if (!ctx.feeNet.empty()) {
        bodyArray.append(makeBodyItem(tr("Network fee:"), QString::fromStdString(Dap::Coin(ctx.feeNet).toCoinsString()), nativeTicker));
    }
    
    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    return formattedInfo;
}

QJsonObject DapTxSrvDexOrderUpdateFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Use TOKEN_SELL as primary token, fallback to TOKEN_BUY
    QString tokenSell = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_SELL);
    if (!tokenSell.isEmpty()) {
        item["token"] = tokenSell;
    } else {
        QString tokenBuy = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_BUY);
        if (!tokenBuy.isEmpty()) {
            item["token"] = tokenBuy;
        }
    }
    
    // Add order hash for tracking
    QString orderHash = paramQ(ctx.effectiveParams, Dap::KeysParam::ORDER_HASH);
    if (!orderHash.isEmpty()) {
        item["order_hash"] = orderHash;
    }
    
    return item;
}


