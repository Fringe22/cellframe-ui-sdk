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
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX v2 cancel all orders");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString pair = params.value(Dap::KeysParam::PAIR).toString();
    if (!pair.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Pair:"), pair));
    }
    
    QString side = params.value(Dap::KeysParam::SIDE).toString();
    if (!side.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Side:"), side));
    }
    
    QString seller = params.value(Dap::KeysParam::SELLER).toString();
    if (!seller.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Seller:"), seller, QString(), true));
    }
    
    QString limit = params.value(Dap::KeysParam::LIMIT).toString();
    if (!limit.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Limit:"), limit));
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

QJsonObject DapTxSrvDexCancelAllFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // CancelAll: extract token from pair if available (e.g. "CELL/KEL" → "CELL")
    QString pair = ctx.effectiveParams.value(Dap::KeysParam::PAIR).toString();
    if (!pair.isEmpty()) {
        QStringList tokens = pair.split('/');
        if (!tokens.isEmpty()) {
            item["token"] = tokens.first();
        }
    }
    
    // Use TOKEN_SELL as fallback
    if (!item.contains("token") || item["token"].toString().isEmpty()) {
        QString tokenSell = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_SELL).toString();
        if (!tokenSell.isEmpty()) {
            item["token"] = tokenSell;
        }
    }
    
    return item;
}


