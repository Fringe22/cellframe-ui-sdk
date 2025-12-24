#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapNetworkStatusRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapNetworkStatusRequest(QObject *parent = nullptr);
    explicit DapNetworkStatusRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
