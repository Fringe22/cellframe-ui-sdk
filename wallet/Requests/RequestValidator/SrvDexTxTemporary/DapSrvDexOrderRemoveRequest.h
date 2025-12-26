#pragma once

#include <QString>

#include "DapRequestBase.h"

/**
 * @brief Temporary CLI-based request for srv_dex order remove
 * 
 * CLI: srv_dex order remove -net <net_name> -order <order_hash> -w <wallet> -fee <fee>
 */
class DapSrvDexOrderRemoveRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexOrderRemoveRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};

