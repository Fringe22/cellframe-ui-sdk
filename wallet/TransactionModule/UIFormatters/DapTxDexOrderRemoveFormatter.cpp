/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxDexOrderRemoveFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxDexOrderRemoveFormatter, "DapTxDexOrderRemove")

DapTxDexOrderRemoveFormatter::DapTxDexOrderRemoveFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxDexOrderRemoveFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX order removal transaction");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString tokenSell = paramQ(params, Dap::KeysParam::TOKEN_SELL);
    QString tokenBuy = paramQ(params, Dap::KeysParam::TOKEN_BUY);
    if (!tokenSell.isEmpty() && !tokenBuy.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Pair:"), tokenSell + "/" + tokenBuy));
    }
    
    QString amount = paramQ(params, Dap::KeysParam::AMOUNT);
    if (!amount.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("You will receive:"), QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), tokenSell));
    }
    
    QString rate = paramQ(params, Dap::KeysParam::RATE);
    if (!rate.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Rate:"), rate));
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

QJsonObject DapTxDexOrderRemoveFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // DEX orders use TOKEN_SELL as the primary token
    QString tokenSell = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_SELL);
    item["token"] = tokenSell;
    
    return item;
}

