/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

class DapTxJsonFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
public:
    explicit DapTxJsonFormatter(QObject* parent = nullptr);
    ~DapTxJsonFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    QString commandName() const override { return QStringLiteral("DapTxJson"); }
};

