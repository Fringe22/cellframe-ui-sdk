/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "IUIFormatter.h"

QJsonObject IUIFormatter::formatForQueueList(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QJsonObject item;

    // === Basic fields ===
    item["network"] = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    item["wallet_name"] = paramQ(params, Dap::KeysParam::WALLET_NAME);
    item["address"] = paramQ(params, Dap::KeysParam::ADDR);
    item["token"] = paramQ(params, Dap::KeysParam::TOKEN_NAME);

    // === Amount formatting ===
    std::string amountStr = paramQ(params, Dap::KeysParam::AMOUNT).toStdString();
    if(DapExpConvert::isExp(amountStr))
        amountStr = DapExpConvert::expToFixed(amountStr);
    item["value"] = QString::fromStdString(Dap::Coin(amountStr).toCoinsString());

    // === Fee formatting ===
    std::string feeStr = paramQ(params, Dap::KeysParam::FEE).toStdString();
    item["fee"] = QString::fromStdString(Dap::Coin(feeStr).toCoinsString());

    if(!ctx.feeNet.empty())
    {
        item[Dap::KeysParam::FEE_NET] = QString::fromStdString(Dap::Coin(ctx.feeNet).toCoinsString());
    }
    if(!ctx.nativeTicker.empty())
    {
        item["fee_token"] = QString::fromStdString(ctx.nativeTicker);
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
    item[Dap::KeysParam::HASH_QUEUE_KEY] = QString::fromStdString(ctx.queueHash);
    item[Dap::JsonKeys::WALLET_ADDRESS] = QString::fromStdString(ctx.walletAddress);

    return item;
}

