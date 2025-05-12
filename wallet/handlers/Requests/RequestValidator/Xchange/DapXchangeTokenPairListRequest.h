#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapXchangeTokenPairListRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapXchangeTokenPairListRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
