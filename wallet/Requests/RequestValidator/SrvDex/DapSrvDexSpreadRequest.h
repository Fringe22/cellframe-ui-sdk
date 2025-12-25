#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvDexSpreadRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexSpreadRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};













