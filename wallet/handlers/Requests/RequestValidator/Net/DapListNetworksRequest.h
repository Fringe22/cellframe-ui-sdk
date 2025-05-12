#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapListNetworksRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapListNetworksRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
