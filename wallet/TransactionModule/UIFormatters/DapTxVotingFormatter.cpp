/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxVotingFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxVotingFormatter, "DapTxVoting")

DapTxVotingFormatter::DapTxVotingFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxVotingFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Voting creation transaction");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString question = paramQ(params, Dap::KeysParam::QUESTION);
    bodyArray.append(makeBodyItem(tr("Question:"), question));
    
    QString options = paramQ(params, Dap::KeysParam::VOTE_OPTIONS);
    bodyArray.append(makeBodyItem(tr("Option:"), options));
    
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

