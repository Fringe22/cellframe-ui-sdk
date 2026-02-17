#pragma once

#include <QString>

#include "RequestValidator/Net/DapFeeRequest.h"

class DapFeeResponse:public DapFeeRequest
{
public:
    DapFeeResponse(QObject *parent=nullptr);
    explicit DapFeeResponse(const OperationContext& context, QObject *parent=nullptr);

    NetworkSpace::FeeInfoStruct getFee(const QVariantMap& a_params);
};
