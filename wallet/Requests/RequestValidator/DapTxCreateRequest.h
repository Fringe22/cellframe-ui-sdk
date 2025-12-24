#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapTxCreateRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapTxCreateRequest(QObject *parent = nullptr);
    explicit DapTxCreateRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
