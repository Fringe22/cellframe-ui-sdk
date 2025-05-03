#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapPollListRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapPollListRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
