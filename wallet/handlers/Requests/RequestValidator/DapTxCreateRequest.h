#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapTxCreateRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapTxCreateRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
