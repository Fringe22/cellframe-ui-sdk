/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "IUIFormatter.h"
#include <QObject>

class DapTxVotingFormatter : public QObject, public IUIFormatter
{
    Q_OBJECT
public:
    explicit DapTxVotingFormatter(QObject* parent = nullptr);
    ~DapTxVotingFormatter() override = default;
    
    QVariantMap format(const OperationContext& ctx) override;
    QString commandName() const override { return QStringLiteral("DapTxVoting"); }
};

