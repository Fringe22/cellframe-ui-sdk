#pragma once

#include <QString>

#include "handlers/Requests/RequestValidator/Net/DapFeeRequest.h"

class DapFeeResponse:public DapFeeRequest
{
public:
    DapFeeResponse(QObject *parent=nullptr);

    NetworkSpace::FeeInfoStruct getFee(const QVariantMap& a_params);
};
