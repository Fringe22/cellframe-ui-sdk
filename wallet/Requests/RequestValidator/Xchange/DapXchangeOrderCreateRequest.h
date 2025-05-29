#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapXchangeOrderCreateRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeOrderCreateRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
