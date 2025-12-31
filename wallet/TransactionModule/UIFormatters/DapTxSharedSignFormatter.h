/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

class DapTxSharedSignFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
public:
    explicit DapTxSharedSignFormatter(QObject* parent = nullptr);
    ~DapTxSharedSignFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    QString commandName() const override { return QStringLiteral("DapTxSharedSign"); }
};

