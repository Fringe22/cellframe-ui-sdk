#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapMempoolCheckRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapMempoolCheckRequest(QObject *parent = nullptr);
    
    /// Constructor with operation context (preferred)
    explicit DapMempoolCheckRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
