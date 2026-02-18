/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxCreateFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"
#include <QJsonDocument>

REGISTER_FORMATTER(DapTxCreateFormatter, "DapTxCreate")

DapTxCreateFormatter::DapTxCreateFormatter(QObject* parent)
    : QObject(parent)
{
}

QVariantMap DapTxCreateFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;

    QString head = tr("Transfer of tokens to another wallet");

    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(WALLET_NAME_TEXT, walletName));

    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(WALLET_ADDRESS_TEXT, walletAddr, QString(), true));

    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(NETWORK_TEXT, network));

    QString addrTo = paramQ(params, Dap::KeysParam::ADDR_TO);
    if(addrTo.isEmpty())
    {
        addrTo = paramQ(params, Dap::KeysParam::ADDR);
    }
    if(addrTo.isEmpty())
    {
        QString addrJson = paramQ(params, Dap::KeysParam::ADDRESSES_TO);
        if(!addrJson.isEmpty())
        {
            QJsonDocument doc = QJsonDocument::fromJson(addrJson.toUtf8());
            if(doc.isArray() && !doc.array().isEmpty())
                addrTo = doc.array().first().toString();
        }
    }
    bodyArray.append(makeBodyItem(SEND_TO_TEXT, addrTo, QString(), true));

    QString amount = paramQ(params, Dap::KeysParam::AMOUNT);
    if(amount.isEmpty())
    {
        QString amountJson = paramQ(params, Dap::KeysParam::AMOUNT_LIST);
        if(!amountJson.isEmpty())
        {
            QJsonDocument doc = QJsonDocument::fromJson(amountJson.toUtf8());
            if(doc.isArray() && !doc.array().isEmpty())
                amount = doc.array().first().toString();
        }
    }
    QString ticker = paramQ(params, Dap::KeysParam::TOKEN_NAME);
    bodyArray.append(makeBodyItem(AMOUNT_TEXT, QString::fromStdString(Dap::Coin(amount.toStdString()).toCoinsString()), ticker));

    if(addrTo == "null")
    {
        head = tr("Burning of tokens.");
    }

    if(params.count(Dap::KeysParam::TSD_ARRAY))
    {
        head = tr("Bridge transaction or other custom transactions.");
    }

    QString fee = paramQ(params, Dap::KeysParam::FEE);
    QString nativeTicker = QString::fromStdString(ctx.nativeTicker);

    if(!fee.isEmpty())
    {
        bodyArray.append(makeBodyItem(FEE_VALIDATOR_TEXT,
                                       QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString()),
                                       nativeTicker));
    }
    if(!ctx.feeNet.empty() && ctx.feeNet != "0" && ctx.feeNet != "0.0")
    {
        bodyArray.append(makeBodyItem(FEE_NET_TEXT,
                                       QString::fromStdString(Dap::Coin(ctx.feeNet).toCoinsString()),
                                       nativeTicker));
    }

    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());

    return formattedInfo;
}

