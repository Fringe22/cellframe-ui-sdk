/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

class DapTxCondFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
public:
    explicit DapTxCondFormatter(QObject* parent = nullptr);
    ~DapTxCondFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    QString commandName() const override { return QStringLiteral("DapTxCond"); }
};

