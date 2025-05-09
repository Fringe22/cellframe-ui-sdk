#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapNetListChainsRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapNetListChainsRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
