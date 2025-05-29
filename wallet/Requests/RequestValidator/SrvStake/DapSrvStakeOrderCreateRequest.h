#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvStakeOrderCreateRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvStakeOrderCreateRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
