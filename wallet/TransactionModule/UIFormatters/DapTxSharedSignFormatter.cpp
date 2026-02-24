/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxSharedSignFormatter.h"
#include "DapUIFormatterFactory.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxSharedSignFormatter, "DapTxSharedSign")

DapTxSharedSignFormatter::DapTxSharedSignFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxSharedSignFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    Q_UNUSED(ctx)
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Shared Funds Sign");
    
    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    if (!walletName.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    }
    
    QString certName = paramQ(params, Dap::KeysParam::CERT_NAME);
    if (!certName.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Certificate:"), certName));
    }
    
    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString txHash = paramQ(params, Dap::KeysParam::TX_HASH);
    if (!txHash.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Hash:"), txHash, QString(), true));
    }
    
    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    return formattedInfo;
}

