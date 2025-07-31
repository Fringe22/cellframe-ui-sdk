#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvStakeRewardRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvStakeRewardRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
}; 