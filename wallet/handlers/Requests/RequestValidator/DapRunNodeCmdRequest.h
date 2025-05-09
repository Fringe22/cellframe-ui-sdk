#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapRunNodeCmdRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapRunNodeCmdRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
