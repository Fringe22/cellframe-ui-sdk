/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapDefaultUIFormatter.h"
#include <QRegularExpression>
#include <QDebug>

#define LOG_TAG "[DapDefaultUIFormatter]"

DapDefaultUIFormatter::DapDefaultUIFormatter(QObject* parent)
    : QObject(parent)
{
}

QVariantMap DapDefaultUIFormatter::format(const OperationContext& ctx)
{
    const QVariantMap& params = ctx.effectiveParams;
    
    QVariantMap result;
    QJsonArray bodyArray;
    
    // Title from command name
    QString head = formatTitle(ctx.commandName);
    
    // === Priority fields (shown first in specific order) ===
    
    // Wallet name
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    if (!walletName.isEmpty()) {
        bodyArray.append(makeBodyItem(WALLET_NAME_LABEL, walletName));
    }
    
    // Wallet address
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    if (!walletAddr.isEmpty()) {
        bodyArray.append(makeBodyItem(WALLET_ADDRESS_LABEL, walletAddr, QString(), true));
    }
    
    // Network
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    if (!network.isEmpty()) {
        bodyArray.append(makeBodyItem(NETWORK_LABEL, network));
    }
    
    // Destination address
    QString addrTo = params.value(Dap::KeysParam::ADDR_TO).toString();
    if (addrTo.isEmpty()) {
        addrTo = params.value(Dap::KeysParam::ADDR).toString();
    }
    if (!addrTo.isEmpty()) {
        bodyArray.append(makeBodyItem(ADDRESS_TO_LABEL, addrTo, QString(), true));
    }
    
    // Amount with token
    QString amount = params.value(Dap::KeysParam::AMOUNT).toString();
    QString token = params.value(Dap::KeysParam::TOKEN_NAME).toString();
    if (token.isEmpty()) {
        token = params.value(Dap::KeysParam::TOKEN_TICKER).toString();
    }
    if (!amount.isEmpty()) {
        QString formattedAmount = QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString());
        bodyArray.append(makeBodyItem(AMOUNT_LABEL, formattedAmount, token));
    }
    
    // === Remaining params (skip already shown and internal) ===
    
    static const QSet<QString> priorityKeys = {
        Dap::KeysParam::WALLET_NAME,
        Dap::KeysParam::WALLET_ADDRESS,
        Dap::KeysParam::NETWORK_NAME,
        Dap::KeysParam::ADDR_TO,
        Dap::KeysParam::ADDR,
        Dap::KeysParam::AMOUNT,
        Dap::KeysParam::TOKEN_NAME,
        Dap::KeysParam::TOKEN_TICKER,
        Dap::KeysParam::FEE,
        Dap::KeysParam::NODE_URL,
        Dap::KeysParam::WALLET_PATH,
        Dap::KeysParam::NEED_SIGN_KEY,
        Dap::KeysParam::DATA_PATH
    };
    
    for (auto it = params.constBegin(); it != params.constEnd(); ++it) {
        const QString& key = it.key();
        
        // Skip already shown and internal keys
        if (priorityKeys.contains(key) || !shouldDisplayKey(key)) {
            continue;
        }
        
        QString value = it.value().toString();
        if (!value.isEmpty()) {
            QString label = formatKeyLabel(key);
            bool isCopyable = key.contains("addr", Qt::CaseInsensitive) ||
                              key.contains("hash", Qt::CaseInsensitive) ||
                              key.contains("pkey", Qt::CaseInsensitive);
            bodyArray.append(makeBodyItem(label, value, QString(), isCopyable));
        }
    }
    
    // === Fee section (shown last) ===
    
    QString nativeTicker = ctx.nativeTicker;
    
    // Validator fee
    QString fee = params.value(Dap::KeysParam::FEE).toString();
    if (!fee.isEmpty()) {
        QString formattedFee = QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString());
        bodyArray.append(makeBodyItem(FEE_VALIDATOR_LABEL, formattedFee, nativeTicker));
    }

    // Network fee
    QString feeNet = ctx.feeNet;
    if (!feeNet.isEmpty() && feeNet != "0" && feeNet != "0.0") {
        QString formattedFeeNet = QString::fromStdString(Dap::Coin(feeNet.toStdString()).toCoinsString());
        bodyArray.append(makeBodyItem(FEE_NET_LABEL, formattedFeeNet, nativeTicker));
    }
    
    result.insert("head", head);
    result.insert("body", bodyArray.toVariantList());
    
    qDebug() << LOG_TAG << "Generated default markup for:" << ctx.commandName
             << "fields:" << bodyArray.size();
    
    return result;
}

QString DapDefaultUIFormatter::formatTitle(const QString& commandName)
{
    // Remove "Dap" prefix and "Tx" prefix
    QString title = commandName;
    if (title.startsWith("Dap")) {
        title = title.mid(3);
    }
    if (title.startsWith("Tx")) {
        title = title.mid(2);
    }
    
    // Split CamelCase: "SharedHold" -> "Shared Hold"
    static QRegularExpression camelCaseRegex("([a-z])([A-Z])");
    title.replace(camelCaseRegex, "\\1 \\2");
    
    // Capitalize first letter
    if (!title.isEmpty()) {
        title[0] = title[0].toUpper();
    }
    
    return title;
}

bool DapDefaultUIFormatter::shouldDisplayKey(const QString& key)
{
    // Skip internal/service keys
    static const QSet<QString> hiddenKeys = {
        "nodeUrl", "nodePath", "dataPath", "walletPath",
        "needSign", "needSignKey", "nodeMode",
        "_internal", "__"
    };
    
    for (const auto& hidden : hiddenKeys) {
        if (key.contains(hidden, Qt::CaseInsensitive)) {
            return false;
        }
    }
    
    // Skip keys starting with underscore
    if (key.startsWith("_")) {
        return false;
    }
    
    return true;
}

QString DapDefaultUIFormatter::formatKeyLabel(const QString& key)
{
    QString label = key;
    
    // Split camelCase
    static QRegularExpression camelCaseRegex("([a-z])([A-Z])");
    label.replace(camelCaseRegex, "\\1 \\2");
    
    // Capitalize first letter
    if (!label.isEmpty()) {
        label[0] = label[0].toUpper();
    }
    
    // Add colon if not present
    if (!label.endsWith(":")) {
        label += ":";
    }
    
    return label;
}

