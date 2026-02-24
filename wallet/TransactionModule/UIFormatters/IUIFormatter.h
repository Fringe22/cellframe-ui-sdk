/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include <QString>
#include <QVariantMap>
#include <QJsonArray>
#include <QJsonObject>
#include <QDateTime>
#include "handlers/DapAbstractCommand.h"  // For OperationContext
#include "DapCoin.h"
#include "DapExpConvert.h"
#include "CommandKeys.h"

/**
 * @brief Interface for UI markup formatters
 * 
 * Formatters are responsible for creating human-readable UI markup
 * from operation context. They are used by:
 * - DapOperationUIManager: confirmation dialogs (format())
 * - DapTransactionQueueController: queue list display (formatForQueueList())
 * 
 * Confirmation dialog format (format()):
 * {
 *     "head": "Operation Title",
 *     "body": [
 *         { "name": "Field:", "info": "value", "additionalInfo": "unit", "copyButton": false },
 *         ...
 *     ]
 * }
 * 
 * Queue list format (formatForQueueList()):
 * {
 *     "network": "...", "wallet_name": "...", "token": "...", 
 *     "value": "...", "fee": "...", "address": "...", ...
 * }
 */
class IUIFormatter
{
public:
    virtual ~IUIFormatter() = default;
    
    /**
     * @brief Format operation data for confirmation dialog
     * 
     * @param ctx Operation context containing:
     *            - effectiveParams: enriched parameters (wallet, fee, etc.)
     *            - nativeTicker, feeNet, feeNetAddr: fee info
     *            - walletAddress, walletPath: wallet info
     *            - commandName: for logging/debugging
     * @return QVariantMap with "head" (title) and "body" (array of field objects)
     */
    virtual QVariantMap format(const OperationContext& ctx) = 0;
    
    /**
     * @brief Format operation data for queue list display
     * 
     * Returns a flat JSON object suitable for displaying in queue/history lists.
     * Default implementation extracts common fields; override for command-specific
     * fields (e.g., token name transformations like "mCELL" for staking).
     * 
     * @param ctx Operation context
     * @return QJsonObject with queue list fields
     */
    virtual QJsonObject formatForQueueList(const OperationContext& ctx);
    
    /**
     * @brief Get the command name this formatter handles
     * @return Command name (e.g., "DapTxCreate")
     */
    virtual QString commandName() const = 0;
    
protected:
    static QString paramQ(const Dap::ParamMap& params, const char* key)
    {
        auto it = params.find(key);
        if(it != params.end())
            return QString::fromStdString(it->second);
        return QString();
    }

    static QString param(const OperationContext& ctx, const char* key)
    {
        return paramQ(ctx.effectiveParams, key);
    }
    
    /**
     * @brief Helper to create a body item object
     */
    static QJsonObject makeBodyItem(const QString& name, 
                                    const QString& info, 
                                    const QString& additionalInfo = QString(),
                                    bool copyButton = false)
    {
        QJsonObject obj;
        if (!name.isEmpty()) {
            obj.insert("name", name);
        }
        if (!info.isEmpty()) {
            obj.insert("info", info);
        }
        if (!additionalInfo.isEmpty()) {
            obj.insert("additionalInfo", additionalInfo);
        }
        obj.insert("copyButton", copyButton);
        return obj;
    }
    
    /**
     * @brief Helper to create a body item with multiple values
     */
    static QJsonObject makeBodyItem(const QString& name,
                                    const QStringList& infoList,
                                    const QString& additionalInfo = QString(),
                                    bool copyButton = false)
    {
        QJsonObject obj;
        if (!name.isEmpty()) {
            obj.insert("name", name);
        }
        if (!infoList.isEmpty()) {
            QJsonArray arr;
            for (const auto& item : infoList) {
                arr.append(item);
            }
            obj.insert("info", arr);
        }
        if (!additionalInfo.isEmpty()) {
            obj.insert("additionalInfo", additionalInfo);
        }
        obj.insert("copyButton", copyButton);
        return obj;
    }
};
