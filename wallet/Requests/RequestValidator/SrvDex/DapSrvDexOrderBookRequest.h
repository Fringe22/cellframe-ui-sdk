#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvDexOrderBookRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexOrderBookRequest(QObject *parent = nullptr);
    DapSrvDexOrderBookRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};













