#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapTxCondCreateRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapTxCondCreateRequest(QObject *parent = nullptr);
    explicit DapTxCondCreateRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
