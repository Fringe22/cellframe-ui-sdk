/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxSrvDexCancelAllFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxSrvDexCancelAllFormatter, "DapTxSrvDexCancelAll")

DapTxSrvDexCancelAllFormatter::DapTxSrvDexCancelAllFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxSrvDexCancelAllFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX v2 cancel all orders");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString pair = paramQ(params, Dap::KeysParam::PAIR);
    if (!pair.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Pair:"), pair));
    }
    
    QString side = paramQ(params, Dap::KeysParam::SIDE);
    if (!side.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Side:"), side));
    }
    
    QString seller = paramQ(params, Dap::KeysParam::SELLER);
    if (!seller.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Seller:"), seller, QString(), true));
    }
    
    QString limit = paramQ(params, Dap::KeysParam::LIMIT);
    if (!limit.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Limit:"), limit));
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

QJsonObject DapTxSrvDexCancelAllFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // CancelAll: extract token from pair if available (e.g. "CELL/KEL" → "CELL")
    QString pair = paramQ(ctx.effectiveParams, Dap::KeysParam::PAIR);
    if (!pair.isEmpty()) {
        QStringList tokens = pair.split('/');
        if (!tokens.isEmpty()) {
            item["token"] = tokens.first();
        }
    }
    
    // Use TOKEN_SELL as fallback
    if (!item.contains("token") || item["token"].toString().isEmpty()) {
        QString tokenSell = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_SELL);
        if (!tokenSell.isEmpty()) {
            item["token"] = tokenSell;
        }
    }
    
    return item;
}


