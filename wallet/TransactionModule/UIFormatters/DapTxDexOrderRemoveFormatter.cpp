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
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX order removal transaction");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString tokenSell = params.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy = params.value(Dap::KeysParam::TOKEN_BUY).toString();
    if (!tokenSell.isEmpty() && !tokenBuy.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Pair:"), tokenSell + "/" + tokenBuy));
    }
    
    QString amount = params.value(Dap::KeysParam::AMOUNT).toString();
    if (!amount.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("You will receive:"), QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), tokenSell));
    }
    
    QString rate = params.value(Dap::KeysParam::RATE).toString();
    if (!rate.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Rate:"), rate));
    }
    
    QString fee = params.value(Dap::KeysParam::FEE).toString();
    QString nativeTicker = ctx.nativeTicker;
    if (!fee.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Validator fee:"), QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString()), nativeTicker));
    }
    if (!ctx.feeNet.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Network fee:"), QString::fromStdString(Dap::Coin(ctx.feeNet.toStdString()).toCoinsString()), nativeTicker));
    }
    
    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    return formattedInfo;
}

QJsonObject DapTxDexOrderRemoveFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // DEX orders use TOKEN_SELL as the primary token
    QString tokenSell = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_SELL).toString();
    item["token"] = tokenSell;
    
    return item;
}

