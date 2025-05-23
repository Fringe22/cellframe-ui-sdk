#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapListTokensRequest:public DapRequestBase
{
public:
    DapListTokensRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
