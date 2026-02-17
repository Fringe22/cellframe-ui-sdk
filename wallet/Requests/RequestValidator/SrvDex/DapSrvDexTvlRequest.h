#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvDexTvlRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexTvlRequest(QObject *parent = nullptr);
    DapSrvDexTvlRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};













