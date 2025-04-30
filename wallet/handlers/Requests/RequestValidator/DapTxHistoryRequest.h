#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapTxHistoryRequest:public DapRequestBase
{
public:
    DapTxHistoryRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
