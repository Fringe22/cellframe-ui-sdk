#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapRunToolCmdRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapRunToolCmdRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
