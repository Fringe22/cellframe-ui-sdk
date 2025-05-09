#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapStakeLockTakeRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapStakeLockTakeRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
