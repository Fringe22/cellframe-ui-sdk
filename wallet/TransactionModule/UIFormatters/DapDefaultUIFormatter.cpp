/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapDefaultUIFormatter.h"
#include <QRegularExpression>
#include <QDebug>
#include <set>

#define LOG_TAG "[DapDefaultUIFormatter]"

DapDefaultUIFormatter::DapDefaultUIFormatter(QObject* parent)
    : QObject(parent)
{
}

QVariantMap DapDefaultUIFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;

    QVariantMap result;
    QJsonArray bodyArray;

    // Title from command name
    QString head = formatTitle(QString::fromStdString(ctx.commandName));

    // === Priority fields (shown first in specific order) ===

    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    if(!walletName.isEmpty())
    {
        bodyArray.append(makeBodyItem(WALLET_NAME_LABEL, walletName));
    }

    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    if(!walletAddr.isEmpty())
    {
        bodyArray.append(makeBodyItem(WALLET_ADDRESS_LABEL, walletAddr, QString(), true));
    }

    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    if(!network.isEmpty())
    {
        bodyArray.append(makeBodyItem(NETWORK_LABEL, network));
    }

    QString addrTo = paramQ(params, Dap::KeysParam::ADDR_TO);
    if(addrTo.isEmpty())
    {
        addrTo = paramQ(params, Dap::KeysParam::ADDR);
    }
    if(!addrTo.isEmpty())
    {
        bodyArray.append(makeBodyItem(ADDRESS_TO_LABEL, addrTo, QString(), true));
    }

    QString amount = paramQ(params, Dap::KeysParam::AMOUNT);
    QString token = paramQ(params, Dap::KeysParam::TOKEN_NAME);
    if(token.isEmpty())
    {
        token = paramQ(params, Dap::KeysParam::TOKEN_TICKER);
    }
    if(!amount.isEmpty())
    {
        QString formattedAmount = QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString());
        bodyArray.append(makeBodyItem(AMOUNT_LABEL, formattedAmount, token));
    }

    // === Remaining params (skip already shown and internal) ===

    static const std::set<std::string> priorityKeys = {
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

    for(auto it = params.cbegin(); it != params.cend(); ++it)
    {
        const std::string& key = it->first;
        QString qKey = QString::fromStdString(key);

        if(priorityKeys.count(key) || !shouldDisplayKey(qKey))
        {
            continue;
        }

        QString value = QString::fromStdString(it->second);
        if(!value.isEmpty())
        {
            QString label = formatKeyLabel(qKey);
            bool isCopyable = qKey.contains("addr", Qt::CaseInsensitive) ||
                              qKey.contains("hash", Qt::CaseInsensitive) ||
                              qKey.contains("pkey", Qt::CaseInsensitive);
            bodyArray.append(makeBodyItem(label, value, QString(), isCopyable));
        }
    }

    // === Fee section (shown last) ===

    QString nativeTicker = QString::fromStdString(ctx.nativeTicker);

    QString fee = paramQ(params, Dap::KeysParam::FEE);
    if(!fee.isEmpty())
    {
        QString formattedFee = QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString());
        bodyArray.append(makeBodyItem(FEE_VALIDATOR_LABEL, formattedFee, nativeTicker));
    }

    if(!ctx.feeNet.empty() && ctx.feeNet != "0" && ctx.feeNet != "0.0")
    {
        QString formattedFeeNet = QString::fromStdString(Dap::Coin(ctx.feeNet).toCoinsString());
        bodyArray.append(makeBodyItem(FEE_NET_LABEL, formattedFeeNet, nativeTicker));
    }

    result.insert("head", head);
    result.insert("body", bodyArray.toVariantList());

    qDebug() << LOG_TAG << "Generated default markup for:" << QString::fromStdString(ctx.commandName)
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

