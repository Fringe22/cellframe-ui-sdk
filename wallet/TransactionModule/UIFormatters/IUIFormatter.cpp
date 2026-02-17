/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "IUIFormatter.h"

QJsonObject IUIFormatter::formatForQueueList(const OperationContext& ctx)
{
    const QVariantMap& params = ctx.effectiveParams;
    QJsonObject item;
    
    // === Basic fields ===
    item["network"] = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    item["wallet_name"] = params.value(Dap::KeysParam::WALLET_NAME).toString();
    item["address"] = params.value(Dap::KeysParam::ADDR).toString();
    item["token"] = params.value(Dap::KeysParam::TOKEN_NAME).toString();
    
    // === Amount formatting ===
    QString valueTransaction = params.value(Dap::KeysParam::AMOUNT).toString();
    if (DapExpConvert::isExp(valueTransaction.toStdString())) {
        valueTransaction = QString::fromStdString(DapExpConvert::expToFixed(valueTransaction.toStdString()));
    }
    item["value"] = QString::fromStdString(Dap::Coin(valueTransaction.toStdString()).toCoinsString());

    // === Fee formatting ===
    QString fee = params.value(Dap::KeysParam::FEE).toString();
    item["fee"] = QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString());

    if (!ctx.feeNet.isEmpty()) {
        item[Dap::KeysParam::FEE_NET] = QString::fromStdString(Dap::Coin(ctx.feeNet.toStdString()).toCoinsString());
    }
    if (!ctx.nativeTicker.isEmpty()) {
        item["fee_token"] = ctx.nativeTicker;
    }
    
    // === Date formatting ===
    item["date_to_secs"] = QString::number(ctx.createdAt);
    QDateTime dt;
    dt.setSecsSinceEpoch(ctx.createdAt);
    item["date"] = dt.toString("yyyy-MM-dd");
    
    // === Static fields ===
    item["direction"] = "to";
    item["tx_status"] = "PROCESSING";
    
    // === Queue identifiers ===
    item[Dap::KeysParam::HASH_QUEUE_KEY] = ctx.queueHash;
    item[Dap::JsonKeys::WALLET_ADDRESS] = ctx.walletAddress;
    
    return item;
}

