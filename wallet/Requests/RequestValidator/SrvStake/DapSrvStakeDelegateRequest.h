#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvStakeDelegateRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvStakeDelegateRequest(QObject *parent = nullptr);
    explicit DapSrvStakeDelegateRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
