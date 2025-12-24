#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapXchangeOrederRemoveRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeOrederRemoveRequest(QObject *parent = nullptr);
    explicit DapXchangeOrederRemoveRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
