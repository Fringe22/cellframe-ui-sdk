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
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX v2 order migration");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString from = params.value(Dap::KeysParam::FROM).toString();
    if (!from.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("From (old tx):"), from, QString(), true));
    }
    
    QString rate = params.value(Dap::KeysParam::RATE).toString();
    if (!rate.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("New rate:"), rate));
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

QJsonObject DapTxSrvDexMigrateFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Migrate: use TOKEN_SELL if available, fallback to TOKEN_BUY
    QString tokenSell = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_SELL).toString();
    if (!tokenSell.isEmpty()) {
        item["token"] = tokenSell;
    } else {
        QString tokenBuy = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_BUY).toString();
        if (!tokenBuy.isEmpty()) {
            item["token"] = tokenBuy;
        }
    }
    
    return item;
}


