/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxJsonFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"

REGISTER_FORMATTER(DapTxJsonFormatter, "DapTxJson")

DapTxJsonFormatter::DapTxJsonFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxJsonFormatter::format(const OperationContext& ctx)
{
    const QVariantMap& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;
    
    QString head = tr("JSON transaction creation");
    
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));
    
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));
    
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    bodyArray.append(makeBodyItem(tr("Network:"), network));
    
    if (params.contains(Dap::KeysParam::ADDRESSES_TO)) {
        QStringList addrToList = params.value(Dap::KeysParam::ADDRESSES_TO).toStringList();
        QStringList amountList = params.value(Dap::KeysParam::AMOUNT_LIST).toStringList();
        QString ticker = params.value(Dap::KeysParam::TOKEN_NAME).toString();
        if (addrToList.size() == amountList.size()) {
            for (int i = 0; i < addrToList.size(); i++) {
                bodyArray.append(makeBodyItem(tr("Send to:"), addrToList[i], QString(), true));
                bodyArray.append(makeBodyItem(tr("Amount:"), QString::fromStdString(Dap::Coin(amountList[i].toStdString()).toCoinsString()), ticker));
            }
        }
    }
    
    if (params.contains(Dap::KeysParam::TSD_ARRAY)) {
        QJsonArray tsdArray = params.value(Dap::KeysParam::TSD_ARRAY).toJsonArray();
        for (const auto& itemValue : std::as_const(tsdArray)) {
            QJsonObject item = itemValue.toObject();
            QString data = item.value("data").toString();
            if (data == "BRIDGE") {
                head += "(BRIDGE)";
                break;
            }
        }
    }
    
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

