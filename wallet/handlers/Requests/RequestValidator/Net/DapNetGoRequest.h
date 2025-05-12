#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapNetGoRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapNetGoRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
