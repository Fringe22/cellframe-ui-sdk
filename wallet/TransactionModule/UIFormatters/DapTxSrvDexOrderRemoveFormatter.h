/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

class DapTxSrvDexOrderRemoveFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
public:
    explicit DapTxSrvDexOrderRemoveFormatter(QObject* parent = nullptr);
    ~DapTxSrvDexOrderRemoveFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    QJsonObject formatForQueueList(const OperationContext& ctx) override;
    QString commandName() const override { return QStringLiteral("DapTxSrvDexOrderRemove"); }
};


