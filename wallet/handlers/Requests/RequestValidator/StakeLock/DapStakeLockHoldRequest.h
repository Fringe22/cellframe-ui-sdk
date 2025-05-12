#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapStakeLockHoldRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapStakeLockHoldRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
