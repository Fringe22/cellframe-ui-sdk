#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapSrvDexFindMatchesRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexFindMatchesRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};


