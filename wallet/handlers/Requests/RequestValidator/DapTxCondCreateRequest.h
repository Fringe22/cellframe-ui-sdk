#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapTxCondCreateRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapTxCondCreateRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
