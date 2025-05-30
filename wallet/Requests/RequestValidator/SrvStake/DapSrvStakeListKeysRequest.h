#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvStakeListKeysRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvStakeListKeysRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
