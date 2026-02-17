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
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("DEX v2 order creation");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString tokenSell = params.value(Dap::KeysParam::TOKEN_SELL).toString();
    QString tokenBuy = params.value(Dap::KeysParam::TOKEN_BUY).toString();
    bodyArray.append(makeBodyItem(tr("Pair:"), tokenSell + "/" + tokenBuy));
    
    QString rate = params.value(Dap::KeysParam::RATE).toString();
    bodyArray.append(makeBodyItem(tr("Rate:"), rate));
    
    QString value = params.value(Dap::KeysParam::VALUE).toString();
    if (!value.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Value:"), Dap::Coin(value).toCoinsString(), tokenSell));
    }
    
    QString fillPolicy = params.value(Dap::KeysParam::FILL_POLICY).toString();
    if (!fillPolicy.isEmpty() && fillPolicy != "any") {
        bodyArray.append(makeBodyItem(tr("Fill policy:"), fillPolicy));
        
        QString minFillValue = params.value(Dap::KeysParam::MIN_FILL_VALUE).toString();
        if (!minFillValue.isEmpty()) {
            bodyArray.append(makeBodyItem(tr("Min fill value:"), minFillValue));
        }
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

QJsonObject DapTxSrvDexOrderCreateFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // SrvDex orders: use TOKEN_SELL as primary token, fallback to TOKEN_BUY
    QString tokenSell = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_SELL).toString();
    if (!tokenSell.isEmpty()) {
        item["token"] = tokenSell;
    } else {
        QString tokenBuy = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_BUY).toString();
        if (!tokenBuy.isEmpty()) {
            item["token"] = tokenBuy;
        }
    }
    
    return item;
}


