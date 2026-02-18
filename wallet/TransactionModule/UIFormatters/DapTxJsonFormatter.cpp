/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapTxJsonFormatter.h"
#include "DapUIFormatterFactory.h"
#include "DapCoin.h"
#include "CommandKeys.h"
#include <QJsonDocument>

REGISTER_FORMATTER(DapTxJsonFormatter, "DapTxJson")

DapTxJsonFormatter::DapTxJsonFormatter(QObject* parent) : QObject(parent) {}

QVariantMap DapTxJsonFormatter::format(const OperationContext& ctx)
{
    const auto& params = ctx.effectiveParams;
    QVariantMap formattedInfo;
    QJsonArray bodyArray;

    QString head = tr("JSON transaction creation");

    QString walletName = paramQ(params, Dap::KeysParam::WALLET_NAME);
    bodyArray.append(makeBodyItem(tr("Wallet name:"), walletName));

    QString walletAddr = paramQ(params, Dap::KeysParam::WALLET_ADDRESS);
    bodyArray.append(makeBodyItem(tr("Wallet addr.:"), walletAddr, QString(), true));

    QString network = paramQ(params, Dap::KeysParam::NETWORK_NAME);
    bodyArray.append(makeBodyItem(tr("Network:"), network));

    QString addrJson = paramQ(params, Dap::KeysParam::ADDRESSES_TO);
    if(!addrJson.isEmpty())
    {
        QJsonArray addrArray = QJsonDocument::fromJson(addrJson.toUtf8()).array();
        QString amountJson = paramQ(params, Dap::KeysParam::AMOUNT_LIST);
        QJsonArray amountArray = QJsonDocument::fromJson(amountJson.toUtf8()).array();
        QString ticker = paramQ(params, Dap::KeysParam::TOKEN_NAME);
        if(addrArray.size() == amountArray.size())
        {
            for(int i = 0; i < addrArray.size(); i++)
            {
                bodyArray.append(makeBodyItem(tr("Send to:"), addrArray[i].toString(), QString(), true));
                bodyArray.append(makeBodyItem(tr("Amount:"), QString::fromStdString(Dap::Coin(amountArray[i].toString().toStdString()).toCoinsString()), ticker));
            }
        }
    }

    QString tsdJson = paramQ(params, Dap::KeysParam::TSD_ARRAY);
    if(!tsdJson.isEmpty())
    {
        QJsonArray tsdArray = QJsonDocument::fromJson(tsdJson.toUtf8()).array();
        for(const auto& itemValue : std::as_const(tsdArray))
        {
            QJsonObject item = itemValue.toObject();
            QString data = item.value("data").toString();
            if(data == "BRIDGE")
            {
                head += "(BRIDGE)";
                break;
            }
        }
    }

    QString fee = paramQ(params, Dap::KeysParam::FEE);
    QString nativeTicker = QString::fromStdString(ctx.nativeTicker);
    if(!fee.isEmpty())
    {
        bodyArray.append(makeBodyItem(tr("Validator fee:"), QString::fromStdString(Dap::Coin(fee.toStdString()).toCoinsString()), nativeTicker));
    }
    if(!ctx.feeNet.empty())
    {
        bodyArray.append(makeBodyItem(tr("Network fee:"), QString::fromStdString(Dap::Coin(ctx.feeNet).toCoinsString()), nativeTicker));
    }

    formattedInfo.insert("head", head);
    formattedInfo.insert("body", bodyArray.toVariantList());
    return formattedInfo;
}

