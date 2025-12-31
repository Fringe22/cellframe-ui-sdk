#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapNetSrvFindOrderRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapNetSrvFindOrderRequest(QObject *parent = nullptr);
    explicit DapNetSrvFindOrderRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
