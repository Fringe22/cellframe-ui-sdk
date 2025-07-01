#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapTxCreateJsonRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapTxCreateJsonRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
