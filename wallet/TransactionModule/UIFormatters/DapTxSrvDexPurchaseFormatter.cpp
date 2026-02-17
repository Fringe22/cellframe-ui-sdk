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
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX v2 purchase");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString orderHash = params.value(Dap::KeysParam::ORDER_HASH).toString();
    if (!orderHash.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Order:"), orderHash, QString(), true));
    }
    
    QString tokenSell = params.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy = params.value(Dap::KeysParam::TOKEN_BUY).toString();
    if (!tokenSell.isEmpty() && !tokenBuy.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Pair:"), tokenSell + "/" + tokenBuy));
    }
    
    QString value = params.value(Dap::KeysParam::VALUE).toString();
    if (!value.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Value:"), Dap::Coin(value).toCoinsString(), tokenSell));
    }
    
    QString fee = params.value(Dap::KeysParam::FEE).toString();
    QString nativeTicker = ctx.nativeTicker;
    if (!fee.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Validator fee:"), Dap::Coin(fee).toCoinsString(), nativeTicker));
    }
    if (!ctx.feeNet.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Network fee:"), Dap::Coin(ctx.feeNet).toCoinsString(), nativeTicker));
    }
    
    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    return formattedInfo;
}

QJsonObject DapTxSrvDexPurchaseFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Purchase: use TOKEN_SELL for what user is spending
    QString tokenSell = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_SELL).toString();
    if (!tokenSell.isEmpty()) {
        item["token"] = tokenSell;
    }
    
    // Add order hash for single order purchase
    QString orderHash = ctx.effectiveParams.value(Dap::KeysParam::ORDER_HASH).toString();
    if (!orderHash.isEmpty()) {
        item["order_hash"] = orderHash;
    }
    
    return item;
}


