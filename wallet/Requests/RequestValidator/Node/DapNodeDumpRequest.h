#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapNodeDumpRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapNodeDumpRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
