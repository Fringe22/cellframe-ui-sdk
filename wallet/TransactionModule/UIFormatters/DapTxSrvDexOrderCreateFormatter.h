/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

class DapTxSrvDexOrderCreateFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
public:
    explicit DapTxSrvDexOrderCreateFormatter(QObject* parent = nullptr);
    ~DapTxSrvDexOrderCreateFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    QJsonObject formatForQueueList(const OperationContext& ctx) override;
    QString commandName() const override { return QStringLiteral("DapTxSrvDexOrderCreate"); }
};


