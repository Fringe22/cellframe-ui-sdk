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
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;

    QString head = tr("Stake lock transaction");

    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));

    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));

    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));

    QString amount = paramQ(params, Dap::KeysParam::AMOUNT);
    QString ticker = paramQ(params, Dap::KeysParam::TOKEN_NAME);
    bodyArray.append(makeBodyItem(tr("Amount:"), QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), ticker));

    QString time = paramQ(params, Dap::KeysParam::TIME_STAKING);
    bodyArray.append(makeBodyItem(tr("Time staking:"), time));

    QString reinvest = paramQ(params, Dap::KeysParam::REINVEST);
    bodyArray.append(makeBodyItem(tr("Reinvest:"), reinvest));

    QString fee = paramQ(params, Dap::KeysParam::FEE);
    QString nativeTicker = QString::fromStdString(ctx.nativeTicker);
    if(!fee.isEmpty())
    {
        bodyArray.append(makeBodyItem(tr("Validator fee:"), QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString()), nativeTicker));
    }
    if(!ctx.feeNet.empty())
    {
        bodyArray.append(makeBodyItem(tr("Network fee:"), QString::fromStdString(Dap::Coin(ctx.feeNet).toCoinsString()), nativeTicker));
    }

    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    return formattedInfo;
}

