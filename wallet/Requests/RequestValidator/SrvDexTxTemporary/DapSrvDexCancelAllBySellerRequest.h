#pragma once

#include <QString>

#include "DapRequestBase.h"

/**
 * @brief Temporary CLI-based request for srv_dex cancel_all_by_seller
 * 
 * CLI: srv_dex cancel_all_by_seller -net <net_name> -seller <addr> -w <wallet> -fee <fee> [-limit <N>] [-dry-run]
 */
class DapSrvDexCancelAllBySellerRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexCancelAllBySellerRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};

