#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapNetSrvOrderCreateRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapNetSrvOrderCreateRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
