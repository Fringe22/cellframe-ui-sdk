/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxStakeInvalidateFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxStakeInvalidateFormatter, "DapTxStakeInvalidate")

DapTxStakeInvalidateFormatter::DapTxStakeInvalidateFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxStakeInvalidateFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Stake invalidate transaction");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString hash = paramQ(params, Dap::KeysParam::TX_HASH);
    bodyArray.append(makeBodyItem(tr("Hash:"), hash, QString(), true));
    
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

QJsonObject DapTxStakeInvalidateFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Stake invalidate uses mCELL (not CELL)
    if (!ctx.nativeTicker.empty()) {
        item["token"] = QString("m%1").arg(QString::fromStdString(ctx.nativeTicker));
    }
    
    return item;
}

