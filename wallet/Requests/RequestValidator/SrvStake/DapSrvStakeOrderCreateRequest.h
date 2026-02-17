#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvStakeOrderCreateRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvStakeOrderCreateRequest(QObject *parent = nullptr);
    explicit DapSrvStakeOrderCreateRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
