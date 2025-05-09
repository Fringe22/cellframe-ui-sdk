#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapXchangeTokenPairHistoryRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeTokenPairHistoryRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
