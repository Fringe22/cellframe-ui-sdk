#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvStakeOrderCreateStakerRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvStakeOrderCreateStakerRequest(QObject *parent = nullptr);
    explicit DapSrvStakeOrderCreateStakerRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
