#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapRemoveChainsRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapRemoveChainsRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
