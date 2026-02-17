#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapXchangeAverageRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeAverageRequest(QObject *parent = nullptr);
    explicit DapXchangeAverageRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
