#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapXchangeTokenPairListRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeTokenPairListRequest(QObject *parent = nullptr);
    explicit DapXchangeTokenPairListRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
