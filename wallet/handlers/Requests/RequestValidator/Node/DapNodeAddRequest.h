#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapNodeAddRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapNodeAddRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
