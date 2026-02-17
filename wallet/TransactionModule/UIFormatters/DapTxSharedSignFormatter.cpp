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
    const QVariantMap& params = ctx.effectiveParams;
    Q_UNUSED(ctx)
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Shared Funds Sign");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    if (!walletName.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    }
    
    QString certName = params.value(Dap::KeysParam::CERT_NAME).toString();
    if (!certName.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Certificate:"), certName));
    }
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    QString txHash = params.value(Dap::KeysParam::TX_HASH).toString();
    if (!txHash.isEmpty()) {
        bodyArray.append(makeBodyItem(tr("Hash:"), txHash, QString(), true));
    }
    
    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    return formattedInfo;
}

