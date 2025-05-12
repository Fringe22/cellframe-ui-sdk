#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapNetSrvFindOrderRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapNetSrvFindOrderRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
