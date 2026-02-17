/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

class DapTxCondRefillFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
public:
    explicit DapTxCondRefillFormatter(QObject* parent = nullptr);
    ~DapTxCondRefillFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    QString commandName() const override { return QStringLiteral("DapTxCondRefill"); }
};

