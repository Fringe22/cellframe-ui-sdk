#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvDexVolumeRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexVolumeRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};













