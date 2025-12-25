#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvDexMarketRateRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexMarketRateRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};













