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
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Shared Funds Take");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString txHash = paramQ(params, Dap::KeysParam::TX_HASH);
    if (!txHash.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Hash:"), txHash, QString(), true));
    }
    
    QString tokenTicker = paramQ(params, Dap::KeysParam::TOKEN_NAME);
    QString toAddr = paramQ(params, Dap::KeysParam::ADDR);
    QString amount = paramQ(params, Dap::KeysParam::AMOUNT);
    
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
    
    QString fee = paramQ(params, Dap::KeysParam::FEE);
    QString nativeTicker = QString::fromStdString(ctx.nativeTicker);
    if (!fee.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Validator fee:"), QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString()), nativeTicker));
    }
    if (!ctx.feeNet.empty() && ctx.feeNet != "0.0" && ctx.feeNet != "0") {
        bodyArray.append(makeBodyItem(tr("Network fee:"), QString::fromStdString(Dap::Coin(ctx.feeNet).toCoinsString()), nativeTicker));
    }
    
    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    return formattedInfo;
}

QJsonObject DapTxSharedTakeFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Shared Take: token from TOKEN_NAME, wallet_name = "account"
    QString token = paramQ(ctx.effectiveParams, Dap::KeysParam::TOKEN_NAME);
    item["token"] = token;
    item["wallet_name"] = "account";
    
    return item;
}

