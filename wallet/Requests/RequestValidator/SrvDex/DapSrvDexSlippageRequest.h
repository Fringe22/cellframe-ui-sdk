#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvDexSlippageRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexSlippageRequest(QObject *parent = nullptr);
    DapSrvDexSlippageRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};













