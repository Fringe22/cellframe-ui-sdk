/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

class DapTxStakeLockFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
public:
    explicit DapTxStakeLockFormatter(QObject* parent = nullptr);
    ~DapTxStakeLockFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    QString commandName() const override { return QStringLiteral("DapTxStakeLock"); }
};

