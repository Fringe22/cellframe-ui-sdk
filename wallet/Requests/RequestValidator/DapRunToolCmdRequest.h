#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapRunToolCmdRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapRunToolCmdRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
