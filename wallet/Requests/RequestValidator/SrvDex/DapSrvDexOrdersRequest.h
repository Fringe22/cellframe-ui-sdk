#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvDexOrdersRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexOrdersRequest(QObject *parent = nullptr);
    DapSrvDexOrdersRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};













