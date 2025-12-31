/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

/**
 * @brief UI Formatter for DapTxCreate command (token transfer)
 * 
 * Formats transaction data for the confirmation dialog when user
 * wants to transfer tokens to another wallet.
 */
class DapTxCreateFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
    
public:
    explicit DapTxCreateFormatter(QObject* parent = nullptr);
    ~DapTxCreateFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    
    QString commandName() const override { return QStringLiteral("DapTxCreate"); }
    
private:
    const QString WALLET_NAME_TEXT = tr("Wallet name:");
    const QString WALLET_ADDRESS_TEXT = tr("Wallet addr.:");
    const QString NETWORK_TEXT = tr("Network:");
    const QString SEND_TO_TEXT = tr("Send to:");
    const QString AMOUNT_TEXT = tr("Amount:");
    const QString FEE_VALIDATOR_TEXT = tr("Validator fee:");
    const QString FEE_NET_TEXT = tr("Network fee:");
};

