#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapMempoolCheckRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapMempoolCheckRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
