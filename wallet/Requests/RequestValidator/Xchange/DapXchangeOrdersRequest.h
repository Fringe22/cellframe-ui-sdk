#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapXchangeOrdersRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeOrdersRequest(QObject *parent = nullptr);
    explicit DapXchangeOrdersRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
