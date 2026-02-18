/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxOrderStakerFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxOrderStakerFormatter, "DapTxOrderStaker")

DapTxOrderStakerFormatter::DapTxOrderStakerFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxOrderStakerFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Staker order creation transaction");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString nativeTicker = QString::fromStdString(ctx.nativeTicker);
    QString amount = paramQ(params, Dap::KeysParam::AMOUNT);
    bodyArray.append(makeBodyItem(tr("Amount:"), QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), nativeTicker));
    
    QString tax = paramQ(params, Dap::KeysParam::TAX);
    bodyArray.append(makeBodyItem(tr("Tax:"), tax));
    
    QString fee = paramQ(params, Dap::KeysParam::FEE);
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

QJsonObject DapTxOrderStakerFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Staker orders use TOKEN_SELL as the primary token
    QString tokenSell = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_SELL);
    item["token"] = tokenSell;
    
    return item;
}

