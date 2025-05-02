#pragma once

#include <QString>

#include "handlers/Requests/RequestValidator/DapListTokensRequest.h"

class DapListTokensResponse:public DapListTokensRequest
{
public:
    DapListTokensResponse(QObject *parent=nullptr);

    QMap<QString, LedgerSpace::TokensData> getListTokens(const QVariantMap& a_params);
};
