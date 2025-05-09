#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapRemoveGDBRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapRemoveGDBRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
