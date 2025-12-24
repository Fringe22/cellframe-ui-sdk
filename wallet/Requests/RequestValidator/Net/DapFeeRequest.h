#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapFeeRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapFeeRequest(QObject *parent = nullptr);
    explicit DapFeeRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
