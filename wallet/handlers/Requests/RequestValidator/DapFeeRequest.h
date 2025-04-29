#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapFeeRequest:public DapRequestBase
{
public:
    DapFeeRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
