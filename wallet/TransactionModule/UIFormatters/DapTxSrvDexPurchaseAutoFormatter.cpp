/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxSrvDexPurchaseAutoFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxSrvDexPurchaseAutoFormatter, "DapTxSrvDexPurchaseAuto")

DapTxSrvDexPurchaseAutoFormatter::DapTxSrvDexPurchaseAutoFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxSrvDexPurchaseAutoFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX v2 auto purchase");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString tokenSell = paramQ(params, Dap::KeysParam::TOKEN_SELL);
    QString tokenBuy = paramQ(params, Dap::KeysParam::TOKEN_BUY);
    bodyArray.append(makeBodyItem(tr("Pair:"), tokenSell + "/" + tokenBuy));
    
    QString value = paramQ(params, Dap::KeysParam::VALUE);
    if (!value.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Value:"), QString::fromStdString(Dap::Coin(value.toStdString()).toCoinsString()), tokenSell));
    }
    
    QString minRate = paramQ(params, Dap::KeysParam::MIN_RATE);
    if (!minRate.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Min rate:"), minRate));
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

QJsonObject DapTxSrvDexPurchaseAutoFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Purchase: use TOKEN_SELL for what user is spending
    QString tokenSell = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_SELL);
    if (!tokenSell.isEmpty()) {
        item["token"] = tokenSell;
    }
    
    return item;
}


