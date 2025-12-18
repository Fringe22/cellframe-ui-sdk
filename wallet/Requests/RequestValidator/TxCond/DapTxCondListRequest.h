#pragma once

#include <QString>
#include "DapRequestBase.h"

class DapTxCondListRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapTxCondListRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};
