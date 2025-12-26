#pragma once

#include <QString>

#include "DapRequestBase.h"

/**
 * @brief Temporary CLI-based request for srv_dex purchase
 * 
 * CLI: srv_dex purchase -net <net_name> -order <order_hash> -w <wallet> -value <value> 
 *      [-unit sell|buy] -fee <fee> [-create_leftover_order] [-leftover_rate <rate>]
 */
class DapSrvDexPurchaseRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexPurchaseRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};

