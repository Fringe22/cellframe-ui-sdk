#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapXchangeTxListRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeTxListRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
