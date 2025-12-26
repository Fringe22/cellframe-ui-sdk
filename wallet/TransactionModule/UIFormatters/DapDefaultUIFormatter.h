/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include "DapCoin.h"
#include "CommandKeys.h"
#include <QObject>

/**
 * @brief Default UI formatter for operations without specific formatters
 * 
 * Generates a basic UI markup from operation parameters automatically.
 * Used as fallback when no specific formatter is registered for a command.
 * 
 * The default formatter:
 * - Creates a title from the command name
 * - Shows common fields (wallet, network, amount, fee)
 * - Iterates over remaining params and displays them
 */
class DapDefaultUIFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
    
public:
    explicit DapDefaultUIFormatter(QObject* parent = nullptr);
    ~DapDefaultUIFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    
    QString commandName() const override { return QStringLiteral("Default"); }  // Handles all commands
    
    /**
     * @brief Convert command name to human-readable title
     * @param commandName e.g., "DapTxCreate" -> "Create Transaction"
     */
    static QString formatTitle(const QString& commandName);
    
    /**
     * @brief Check if a key should be displayed to user
     */
    static bool shouldDisplayKey(const QString& key);
    
    /**
     * @brief Convert key name to human-readable label
     * @param key e.g., "walletName" -> "Wallet name:"
     */
    static QString formatKeyLabel(const QString& key);
    
private:
    
    // Common field labels
    const QString WALLET_NAME_LABEL = tr("Wallet name:");
    const QString WALLET_ADDRESS_LABEL = tr("Wallet addr.:");
    const QString NETWORK_LABEL = tr("Network:");
    const QString AMOUNT_LABEL = tr("Amount:");
    const QString FEE_VALIDATOR_LABEL = tr("Validator fee:");
    const QString FEE_NET_LABEL = tr("Network fee:");
    const QString TOKEN_LABEL = tr("Token:");
    const QString ADDRESS_TO_LABEL = tr("Send to:");
};

