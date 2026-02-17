/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxStakeLockFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxStakeLockFormatter, "DapTxStakeLock")

DapTxStakeLockFormatter::DapTxStakeLockFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxStakeLockFormatter::format(const OperationContext& ctx)
{
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Stake lock transaction");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString amount = params.value(Dap::KeysParam::AMOUNT).toString();
    QString ticker = params.value(Dap::KeysParam::TOKEN_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Amount:"), QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), ticker));
    
    QString time = params.value(Dap::KeysParam::TIME_STAKING).toString();
    bodyArray.append(makeBodyItem(tr("Time staking:"), time));
    
    QString reinvest = params.value(Dap::KeysParam::REINVEST).toString();
    bodyArray.append(makeBodyItem(tr("Reinvest:"), reinvest));
    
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

