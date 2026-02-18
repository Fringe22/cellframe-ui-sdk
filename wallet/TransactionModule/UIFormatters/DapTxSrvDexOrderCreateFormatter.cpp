/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxSrvDexOrderCreateFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxSrvDexOrderCreateFormatter, "DapTxSrvDexOrderCreate")

DapTxSrvDexOrderCreateFormatter::DapTxSrvDexOrderCreateFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxSrvDexOrderCreateFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX v2 order creation");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString tokenSell = paramQ(params, Dap::KeysParam::TOKEN_SELL);
    QString tokenBuy = paramQ(params, Dap::KeysParam::TOKEN_BUY);
    bodyArray.append(makeBodyItem(tr("Pair:"), tokenSell + "/" + tokenBuy));
    
    QString rate = paramQ(params, Dap::KeysParam::RATE);
    bodyArray.append(makeBodyItem(tr("Rate:"), rate));
    
    QString value = paramQ(params, Dap::KeysParam::VALUE);
    if (!value.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Value:"), QString::fromStdString(Dap::Coin(value.toStdString()).toCoinsString()), tokenSell));
    }
    
    QString fillPolicy = paramQ(params, Dap::KeysParam::FILL_POLICY);
    if (!fillPolicy.isEmpty() && fillPolicy != "any") {
        bodyArray.append(makeBodyItem(tr("Fill policy:"), fillPolicy));
        
        QString minFillValue = paramQ(params, Dap::KeysParam::MIN_FILL_VALUE);
        if (!minFillValue.isEmpty()) {
            bodyArray.append(makeBodyItem(tr("Min fill value:"), minFillValue));
        }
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

QJsonObject DapTxSrvDexOrderCreateFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // SrvDex orders: use TOKEN_SELL as primary token, fallback to TOKEN_BUY
    QString tokenSell = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_SELL);
    if (!tokenSell.isEmpty()) {
        item["token"] = tokenSell;
    } else {
        QString tokenBuy = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_BUY);
        if (!tokenBuy.isEmpty()) {
            item["token"] = tokenBuy;
        }
    }
    
    return item;
}


