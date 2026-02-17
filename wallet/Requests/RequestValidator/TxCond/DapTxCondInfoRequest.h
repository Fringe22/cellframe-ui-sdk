#pragma once

#include <QString>
#include "DapRequestBase.h"

class DapTxCondInfoRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapTxCondInfoRequest(QObject *parent = nullptr);
    explicit DapTxCondInfoRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
