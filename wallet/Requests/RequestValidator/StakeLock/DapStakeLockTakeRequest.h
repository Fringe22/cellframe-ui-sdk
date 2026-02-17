#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapStakeLockTakeRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapStakeLockTakeRequest(QObject *parent = nullptr);
    explicit DapStakeLockTakeRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
