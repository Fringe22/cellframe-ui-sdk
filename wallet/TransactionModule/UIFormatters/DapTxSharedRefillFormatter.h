/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

/**
 * @brief UI Formatter for DapTxSharedRefill command
 */
class DapTxSharedRefillFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
    
public:
    explicit DapTxSharedRefillFormatter(QObject* parent = nullptr);
    ~DapTxSharedRefillFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    QJsonObject formatForQueueList(const OperationContext& ctx) override;
    
    QString commandName() const override { return QStringLiteral("DapTxSharedRefill"); }
};

