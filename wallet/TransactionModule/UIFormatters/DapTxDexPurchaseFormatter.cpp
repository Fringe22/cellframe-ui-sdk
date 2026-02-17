/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxDexPurchaseFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxDexPurchaseFormatter, "DapTxDexPurchase")

DapTxDexPurchaseFormatter::DapTxDexPurchaseFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxDexPurchaseFormatter::format(const OperationContext& ctx)
{
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX order purchase transaction");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString hash = params.value(Dap::KeysParam::TX_HASH).toString();
    bodyArray.append(makeBodyItem(tr("Hash:"), hash, QString(), true));
    
    QString tokenSell = params.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy = params.value(Dap::KeysParam::TOKEN_BUY).toString();
    if (!tokenSell.isEmpty() && !tokenBuy.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Pair:"), tokenSell + "/" + tokenBuy));
    }
    
    QString amount = params.value(Dap::KeysParam::AMOUNT).toString();
    bodyArray.append(makeBodyItem(tr("Amount:"), QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), tokenBuy));
    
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

