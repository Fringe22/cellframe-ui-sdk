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
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX order purchase transaction");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString hash = paramQ(params, Dap::KeysParam::TX_HASH);
    bodyArray.append(makeBodyItem(tr("Hash:"), hash, QString(), true));
    
    QString tokenSell = paramQ(params, Dap::KeysParam::TOKEN_SELL);
    QString tokenBuy = paramQ(params, Dap::KeysParam::TOKEN_BUY);
    if (!tokenSell.isEmpty() && !tokenBuy.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Pair:"), tokenSell + "/" + tokenBuy));
    }
    
    QString amount = paramQ(params, Dap::KeysParam::AMOUNT);
    bodyArray.append(makeBodyItem(tr("Amount:"), QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), tokenBuy));
    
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

