#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapStakeLockHoldRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapStakeLockHoldRequest(QObject *parent = nullptr);
    explicit DapStakeLockHoldRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
