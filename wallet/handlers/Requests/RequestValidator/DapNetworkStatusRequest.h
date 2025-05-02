#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapNetworkStatusRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapNetworkStatusRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
