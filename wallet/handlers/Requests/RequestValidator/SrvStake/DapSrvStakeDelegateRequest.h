#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapSrvStakeDelegateRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvStakeDelegateRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
