#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvDexPairsRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexPairsRequest(QObject *parent = nullptr);
    DapSrvDexPairsRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};













