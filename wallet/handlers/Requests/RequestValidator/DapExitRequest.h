#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapExitRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapExitRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
