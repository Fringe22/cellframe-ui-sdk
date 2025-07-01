#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapXchangeAverageRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeAverageRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
