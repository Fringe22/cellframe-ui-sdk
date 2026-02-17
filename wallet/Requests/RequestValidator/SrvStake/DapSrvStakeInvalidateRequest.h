#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvStakeInvalidateRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvStakeInvalidateRequest(QObject *parent = nullptr);
    explicit DapSrvStakeInvalidateRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
