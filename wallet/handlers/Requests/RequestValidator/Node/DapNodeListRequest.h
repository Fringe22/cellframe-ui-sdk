#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapNodeListRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapNodeListRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
