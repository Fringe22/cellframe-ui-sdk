#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapXchangeOrederRemoveRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeOrederRemoveRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
