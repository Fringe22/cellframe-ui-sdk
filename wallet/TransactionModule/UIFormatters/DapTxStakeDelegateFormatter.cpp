/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxStakeDelegateFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxStakeDelegateFormatter, "DapTxStakeDelegate")

DapTxStakeDelegateFormatter::DapTxStakeDelegateFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxStakeDelegateFormatter::format(const OperationContext& ctx)
{
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Stake delegate transaction");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString amount = params.value(Dap::KeysParam::AMOUNT).toString();
    QString nativeTicker = ctx.nativeTicker;
    bodyArray.append(makeBodyItem(tr("Amount:"), QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), 
                                   QString("m%1").arg(nativeTicker)));
    
    QString certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Certificate:"), certName));
    
    QString fee = params.value(Dap::KeysParam::FEE).toString();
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

QJsonObject DapTxStakeDelegateFormatter::formatForQueueList(const OperationContext& ctx)
{
    QJsonObject item = IUIFormatter::formatForQueueList(ctx);
    
    // Stake delegate uses mCELL (not CELL)
    if (!ctx.nativeTicker.isEmpty()) {
        item["token"] = QString("m%1").arg(ctx.nativeTicker);
    }
    
    return item;
}

