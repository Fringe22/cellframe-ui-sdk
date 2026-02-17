#pragma once

#include <QString>

#include "RequestValidator/DapVersionRequest.h"

class DapVersionResponse:public DapVersionRequest
{
public:
    DapVersionResponse(QObject *parent=nullptr);
    explicit DapVersionResponse(const OperationContext& context, QObject *parent=nullptr);

    QString getVersion(const QVariantMap& a_params);
};
