#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapLedgerInfoRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapLedgerInfoRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
