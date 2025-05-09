#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapXchangePurchaseRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangePurchaseRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
