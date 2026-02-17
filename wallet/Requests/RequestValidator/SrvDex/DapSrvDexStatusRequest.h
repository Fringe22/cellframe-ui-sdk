#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvDexStatusRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexStatusRequest(QObject *parent = nullptr);
    DapSrvDexStatusRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};













