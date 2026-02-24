/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxSrvDexPurchaseFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxSrvDexPurchaseFormatter, "DapTxSrvDexPurchase")

DapTxSrvDexPurchaseFormatter::DapTxSrvDexPurchaseFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxSrvDexPurchaseFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX v2 purchase");
    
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
    
    QString tokenSell = paramQ(params, Dap::KeysParam::TOKEN_SELL);
    QString tokenBuy = paramQ(params, Dap::KeysParam::TOKEN_BUY);
    if (!tokenSell.isEmpty() && !tokenBuy.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Pair:"), tokenSell + "/" + tokenBuy));
    }
    
    QString value = paramQ(params, Dap::KeysParam::VALUE);
    if (!value.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Value:"), QString::fromStdString(Dap::Coin(value.toStdString()).toCoinsString()), tokenSell));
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

QJsonObject DapTxSrvDexPurchaseFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Purchase: use TOKEN_SELL for what user is spending
    QString tokenSell = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_SELL);
    if (!tokenSell.isEmpty()) {
        item["token"] = tokenSell;
    }
    
    // Add order hash for single order purchase
    QString orderHash = paramQ(ctx.effectiveParams, Dap::KeysParam::ORDER_HASH);
    if (!orderHash.isEmpty()) {
        item["order_hash"] = orderHash;
    }
    
    return item;
}


