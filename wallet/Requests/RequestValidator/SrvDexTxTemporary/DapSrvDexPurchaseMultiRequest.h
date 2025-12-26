#pragma once

#include <QString>

#include "DapRequestBase.h"

/**
 * @brief Temporary CLI-based request for srv_dex purchase_multi
 * 
 * CLI: srv_dex purchase_multi -net <net_name> -orders <hash1,hash2,...> -w <wallet> -value <value>
 *      [-unit sell|buy] -fee <fee> [-create_leftover_order] [-leftover_rate <rate>]
 */
class DapSrvDexPurchaseMultiRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexPurchaseMultiRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};

