#pragma once

#include <QString>

#include "RequestValidator/DapVersionRequest.h"

class DapVersionResponse:public DapVersionRequest
{
public:
    DapVersionResponse(QObject *parent=nullptr);

    QString getVersion(const QVariantMap& a_params);
};
