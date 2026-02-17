/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxSharedHoldFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxSharedHoldFormatter, "DapTxSharedHold")

DapTxSharedHoldFormatter::DapTxSharedHoldFormatter(QObject* parent)
    : QObject(parent)
{
}

QVariantMap DapTxSharedHoldFormatter::format(const OperationContext& ctx)
{
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Shared Funds Hold");
    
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
    
    // Signs minimum (optional)
    QString signsMinimum = params.value(Dap::KeysParam::SIGNS_MINIMUM).toString();
    if (!signsMinimum.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Signs minimum:"), signsMinimum));
    }
    
    // pKey hashes (optional)
    QString pkeyHashes = params.value(Dap::KeysParam::PKEY_HASHES).toString();
    if (!pkeyHashes.isEmpty()) {
        if (pkeyHashes.contains(',')) {
            bodyArray.append(makeBodyItem(tr("pKey hashes:"), 
                                           pkeyHashes.split(','), 
                                           QString(), true));
        } else {
            bodyArray.append(makeBodyItem(tr("pKey hashes:"), 
                                           pkeyHashes, 
                                           QString(), true));
        }
    }
    
    // Tag (optional)
    QString tag = params.value(Dap::KeysParam::TAG).toString();
    if (!tag.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Tag:"), tag));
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

QJsonObject DapTxSharedHoldFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Shared Hold: token from TOKEN_NAME, address = "account"
    QString token = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_NAME).toString();
    item["token"] = token;
    item["address"] = "account";
    
    return item;
}

