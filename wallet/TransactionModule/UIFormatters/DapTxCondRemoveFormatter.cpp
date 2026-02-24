/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxCondRemoveFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxCondRemoveFormatter, "DapTxCondRemove")

DapTxCondRemoveFormatter::DapTxCondRemoveFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxCondRemoveFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;

    QString head = tr("Conditional transaction removal");

    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));

    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));

    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));

    QString txHash = paramQ(params, Dap::KeysParam::TX_HASH);
    if(!txHash.isEmpty())
    {
        bodyArray.append(makeBodyItem(tr("Hash:"), txHash, QString(), true));
    }

    QString srvUid = paramQ(params, Dap::KeysParam::SRV_UID);
    if(!srvUid.isEmpty())
    {
        bodyArray.append(makeBodyItem(tr("Service UID:"), srvUid));
    }

    QString fee = paramQ(params, Dap::KeysParam::FEE);
    QString nativeTicker = QString::fromStdString(ctx.nativeTicker);
    if(!fee.isEmpty())
    {
        bodyArray.append(makeBodyItem(tr("Validator fee:"), QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString()), nativeTicker));
    }
    if(!ctx.feeNet.empty() && ctx.feeNet != "0.0" && ctx.feeNet != "0")
    {
        bodyArray.append(makeBodyItem(tr("Network fee:"), QString::fromStdString(Dap::Coin(ctx.feeNet).toCoinsString()), nativeTicker));
    }

    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    return formattedInfo;
}

