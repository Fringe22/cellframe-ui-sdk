#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapMempoolListRequest:public DapRequestBase
{
public:
    DapMempoolListRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
