#pragma once

#include <QString>

#include "DapRequestBase.h"

/**
 * @brief Temporary CLI-based request for srv_dex order update
 * 
 * CLI: srv_dex order update -net <net_name> -order <root_hash> -w <wallet> -value <value> -fee <fee>
 */
class DapSrvDexOrderUpdateRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapSrvDexOrderUpdateRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
};

