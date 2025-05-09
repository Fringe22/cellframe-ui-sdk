#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapNodeDelRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapNodeDelRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
