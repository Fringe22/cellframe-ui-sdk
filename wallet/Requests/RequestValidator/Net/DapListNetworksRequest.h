#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapListNetworksRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapListNetworksRequest(QObject *parent = nullptr);
    
    /// Constructor with operation context (preferred)
    explicit DapListNetworksRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
