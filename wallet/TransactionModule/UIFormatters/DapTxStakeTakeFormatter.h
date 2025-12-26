/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

class DapTxStakeTakeFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
public:
    explicit DapTxStakeTakeFormatter(QObject* parent = nullptr);
    ~DapTxStakeTakeFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    QString commandName() const override { return QStringLiteral("DapTxStakeTake"); }
};

