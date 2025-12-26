#pragma once

#include <QString>

#include "DapRequestBase.h"

/**
 * @brief Temporary CLI-based request for srv_dex purchase_auto
 * 
 * CLI: srv_dex purchase_auto -net <net_name> -token_sell <ticker> -token_buy <ticker> -w <wallet> -value <value>
 *      [-unit sell|buy] [-min_rate <r>] [-fee <value>] [-create_leftover_order] [-leftover_rate <rate>] [-dry-run]
 */
class DapSrvDexPurchaseAutoRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexPurchaseAutoRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};

