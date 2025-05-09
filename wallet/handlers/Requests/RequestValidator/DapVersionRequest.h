#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapVersionRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapVersionRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
