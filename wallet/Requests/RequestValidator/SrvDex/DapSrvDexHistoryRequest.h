#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvDexHistoryRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexHistoryRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};













