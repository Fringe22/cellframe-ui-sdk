/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxSrvDexMigrateFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxSrvDexMigrateFormatter, "DapTxSrvDexMigrate")

DapTxSrvDexMigrateFormatter::DapTxSrvDexMigrateFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxSrvDexMigrateFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX v2 order migration");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString from = paramQ(params, Dap::KeysParam::FROM);
    if (!from.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("From (old tx):"), from, QString(), true));
    }
    
    QString rate = paramQ(params, Dap::KeysParam::RATE);
    if (!rate.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("New rate:"), rate));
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

QJsonObject DapTxSrvDexMigrateFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Migrate: use TOKEN_SELL if available, fallback to TOKEN_BUY
    QString tokenSell = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_SELL);
    if (!tokenSell.isEmpty()) {
        item["token"] = tokenSell;
    } else {
        QString tokenBuy = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_BUY);
        if (!tokenBuy.isEmpty()) {
            item["token"] = tokenBuy;
        }
    }
    
    return item;
}


