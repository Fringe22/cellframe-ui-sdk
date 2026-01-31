#pragma once

#include <QString>

#include "RequestValidator/DapListTokensRequest.h"

class DapListTokensResponse:public DapListTokensRequest
{
public:
    DapListTokensResponse(QObject *parent=nullptr);
    explicit DapListTokensResponse(const OperationContext& context, QObject *parent=nullptr);

    QMap<QString, LedgerSpace::TokensData> getListTokens(const QVariantMap& a_params);
};
