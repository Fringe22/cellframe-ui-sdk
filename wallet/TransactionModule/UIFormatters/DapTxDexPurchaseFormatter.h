/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

class DapTxDexPurchaseFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
public:
    explicit DapTxDexPurchaseFormatter(QObject* parent = nullptr);
    ~DapTxDexPurchaseFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    QString commandName() const override { return QStringLiteral("DapTxDexPurchase"); }
};

