/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxCreateFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxCreateFormatter, "DapTxCreate")

DapTxCreateFormatter::DapTxCreateFormatter(QObject* parent)
    : QObject(parent)
{
}

QVariantMap DapTxCreateFormatter::format(const OperationContext& ctx)
{
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("Transfer of tokens to another wallet");
    
    // Wallet name
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(WALLET_NAME_TEXT, walletName));
    
    // Wallet address
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(makeBodyItem(WALLET_ADDRESS_TEXT, walletAddr, QString(), true));
    
    // Network
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(NETWORK_TEXT, network));
    
    // Destination address
    QString addrTo = params.value(Dap::KeysParam::ADDR_TO).toString();
    if (addrTo.isEmpty()) {
        // Fallback to ADDR for backward compatibility
        addrTo = params.value(Dap::KeysParam::ADDR).toString();
    }
    if (addrTo.isEmpty()) {
        // Try ADDRESSES_TO array
        QJsonArray addrArray = params.value(Dap::KeysParam::ADDRESSES_TO).toJsonArray();
        if (!addrArray.isEmpty()) {
            addrTo = addrArray.first().toString();
        }
    }
    bodyArray.append(makeBodyItem(SEND_TO_TEXT, addrTo, QString(), true));
    
    // Amount
    QString amount = params.value(Dap::KeysParam::AMOUNT).toString();
    if (amount.isEmpty()) {
        QJsonArray amountArray = params.value(Dap::KeysParam::AMOUNT_LIST).toJsonArray();
        if (!amountArray.isEmpty()) {
            amount = amountArray.first().toString();
        }
    }
    QString ticker = params.value(Dap::KeysParam::TOKEN_NAME).toString();
    bodyArray.append(makeBodyItem(AMOUNT_TEXT, QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), ticker));
    
    // Modify title for special cases
    if (addrTo == "null") {
        head = tr("Burning of tokens.");
    }
    
    if (params.contains(Dap::KeysParam::TSD_ARRAY)) {
        head = tr("Bridge transaction or other custom transactions.");
    }
    
    // Fees
    QString fee = params.value(Dap::KeysParam::FEE).toString();
    QString feeNet = ctx.feeNet;
    QString nativeTicker = ctx.nativeTicker;
    
    if (!fee.isEmpty()) {
        bodyArray.append(makeBodyItem(FEE_VALIDATOR_TEXT,
                                       QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString()),
                                       nativeTicker));
    }
    if (!feeNet.isEmpty() && feeNet != "0" && feeNet != "0.0") {
        bodyArray.append(makeBodyItem(FEE_NET_TEXT,
                                       QString::fromStdString(Dap::Coin(feeNet.toStdString()).toCoinsString()),
                                       nativeTicker));
    }
    
    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    
    return formattedInfo;
}

