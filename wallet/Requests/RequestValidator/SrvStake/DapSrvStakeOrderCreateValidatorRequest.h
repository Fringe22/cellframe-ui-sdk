#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvStakeOrderCreateValidatorRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvStakeOrderCreateValidatorRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
