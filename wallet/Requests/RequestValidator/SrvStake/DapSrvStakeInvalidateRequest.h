#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvStakeInvalidateRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvStakeInvalidateRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
