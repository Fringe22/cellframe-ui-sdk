#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapPollCreateRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapPollCreateRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
