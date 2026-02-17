/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxVoteFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxVoteFormatter, "DapTxVote")

DapTxVoteFormatter::DapTxVoteFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxVoteFormatter::format(const OperationContext& ctx)
{
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Voting transaction");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString hash = params.value(Dap::KeysParam::TX_HASH).toString();
    bodyArray.append(makeBodyItem(tr("Hash:"), hash, QString(), true));
    
    QString index = params.value(Dap::KeysParam::OPTION_IDX).toString();
    bodyArray.append(makeBodyItem(tr("Index:"), index));
    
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

