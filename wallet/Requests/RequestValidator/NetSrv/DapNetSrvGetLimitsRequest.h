#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapNetSrvGetLimitsRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapNetSrvGetLimitsRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
