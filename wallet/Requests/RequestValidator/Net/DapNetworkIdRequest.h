#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapNetworkIdRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapNetworkIdRequest(QObject *parent = nullptr);
    explicit DapNetworkIdRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
