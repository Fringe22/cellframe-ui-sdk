#pragma once

#include <QString>

#include "DapRequestBase.h"

/**
 * @brief Temporary CLI-based request for srv_dex migrate
 * 
 * CLI: srv_dex migrate -net <net_name> -from <tx[:idx]> -rate <RATE> -fee <FEE> -w <wallet>
 */
class DapSrvDexMigrateRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexMigrateRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};

