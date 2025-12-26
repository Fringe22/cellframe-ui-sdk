#pragma once

#include <QString>

#include "DapRequestBase.h"

/**
 * @brief Temporary CLI-based request for srv_dex order create
 * 
 * CLI: srv_dex order create -net <net_name> -token_sell <ticker> -token_buy <ticker> 
 *      -w <wallet> -value <value> -rate <rate> -fee <fee>
 */
class DapSrvDexOrderCreateRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexOrderCreateRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};

