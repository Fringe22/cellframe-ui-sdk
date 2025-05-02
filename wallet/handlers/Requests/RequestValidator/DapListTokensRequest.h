#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapListTokensRequest:public DapRequestBase
{
public:
    DapListTokensRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
