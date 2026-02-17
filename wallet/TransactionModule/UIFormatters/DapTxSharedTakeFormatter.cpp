/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxSharedTakeFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxSharedTakeFormatter, "DapTxSharedTake")

DapTxSharedTakeFormatter::DapTxSharedTakeFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxSharedTakeFormatter::format(const OperationContext& ctx)
{
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Shared Funds Take");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString txHash = params.value(Dap::KeysParam::TX_HASH).toString();
    if (!txHash.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Hash:"), txHash, QString(), true));
    }
    
    QString tokenTicker = params.value(Dap::KeysParam::TOKEN_NAME).toString();
    QString toAddr = params.value(Dap::KeysParam::ADDR).toString();
    QString amount = params.value(Dap::KeysParam::AMOUNT).toString();
    
    QStringList addresses = toAddr.split(",", Qt::SkipEmptyParts);
    if (addresses.length() > 1) {
        QStringList amounts = amount.split(",", Qt::SkipEmptyParts);
        if (amounts.length() == addresses.length()) {
            for (int i = 0; i < addresses.length(); i++) {
                bodyArray.append(makeBodyItem(tr("Send to:"), addresses[i], QString(), true));
                bodyArray.append(makeBodyItem(tr("Amount:"), QString::fromStdString(Dap::Coin(amounts[i].toStdString()).toCoinsString()), tokenTicker));
            }
        }
    } else if (!toAddr.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Send to:"), toAddr, QString(), true));
        bodyArray.append(makeBodyItem(tr("Amount:"), QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), tokenTicker));
    }
    
    QString fee = params.value(Dap::KeysParam::FEE).toString();
    QString nativeTicker = ctx.nativeTicker;
    if (!fee.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Validator fee:"), QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString()), nativeTicker));
    }
    if (!ctx.feeNet.isEmpty() && ctx.feeNet != "0.0" && ctx.feeNet != "0") {
        bodyArray.append(makeBodyItem(tr("Network fee:"), QString::fromStdString(Dap::Coin(ctx.feeNet.toStdString()).toCoinsString()), nativeTicker));
    }
    
    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    return formattedInfo;
}

QJsonObject DapTxSharedTakeFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Shared Take: token from TOKEN_NAME, wallet_name = "account"
    QString token = ctx.effectiveParams.value(Dap::KeysParam::TOKEN_NAME).toString();
    item["token"] = token;
    item["wallet_name"] = "account";
    
    return item;
}

