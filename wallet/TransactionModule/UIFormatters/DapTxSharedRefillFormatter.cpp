/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxSharedRefillFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxSharedRefillFormatter, "DapTxSharedRefill")

DapTxSharedRefillFormatter::DapTxSharedRefillFormatter(QObject* parent)
    : QObject(parent)
{
}

QVariantMap DapTxSharedRefillFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Shared Funds Refill");
    
    // Wallet name
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    // Network
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    // Amount with token
    QString tokenTicker = paramQ(params, Dap::KeysParam::TOKEN_NAME);
    QString amount = paramQ(params, Dap::KeysParam::AMOUNT);
    bodyArray.append(makeBodyItem(tr("Amount:"),
                                   QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()),
                                   tokenTicker));
    
    // TX hash
    QString txHash = paramQ(params, Dap::KeysParam::TX_HASH);
    if (!txHash.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Hash:"),
                                       txHash,
                                       QString(), true));
    }
    
    // Fees
    QString fee = paramQ(params, Dap::KeysParam::FEE);
    QString nativeTicker = QString::fromStdString(ctx.nativeTicker);
    
    if (!fee.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Validator fee:"),
                                       QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString()),
                                       nativeTicker));
    }
    if (!ctx.feeNet.empty() && ctx.feeNet != "0.0" && ctx.feeNet != "0") {
        bodyArray.append(makeBodyItem(tr("Network fee:"),
                                       QString::fromStdString(Dap::Coin(ctx.feeNet).toCoinsString()),
                                       nativeTicker));
    }
    
    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    
    return formattedInfo;
}

QJsonObject DapTxSharedRefillFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Shared Refill: token from TOKEN_NAME, address = "account"
    QString token = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_NAME);
    item["token"] = token;
    item["address"] = "account";
    
    return item;
}

