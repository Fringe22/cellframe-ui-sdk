#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapXchangePurchaseRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangePurchaseRequest(QObject *parent = nullptr);
    explicit DapXchangePurchaseRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
