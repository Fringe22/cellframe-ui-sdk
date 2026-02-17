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
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Shared Funds Refill");
    
    // Wallet name
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    // Network
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    // Amount with token
    QString tokenTicker = params.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString amount = params.value(Dap::KeysParam::AMOUNT).toString();
    bodyArray.append(makeBodyItem(tr("Amount:"), 
                                   QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), 
                                   tokenTicker));
    
    // TX hash
    QString txHash = params.value(Dap::KeysParam::TX_HASH).toString();
    if (!txHash.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Hash:"), 
                                       txHash, 
                                       QString(), true));
    }
    
    // Fees
    QString fee = params.value(Dap::KeysParam::FEE).toString();
    QString feeNet = ctx.feeNet;
    QString nativeTicker = ctx.nativeTicker;
    
    if (!fee.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Validator fee:"), 
                                       QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString()), 
                                       nativeTicker));
    }
    if (!feeNet.isEmpty() && feeNet != "0.0" && feeNet != "0") {
        bodyArray.append(makeBodyItem(tr("Network fee:"), 
                                       QString::fromStdString(Dap::Coin(feeNet.toStdString()).toCoinsString()), 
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
    QString token = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_NAME).toString();
    item["token"] = token;
    item["address"] = "account";
    
    return item;
}

