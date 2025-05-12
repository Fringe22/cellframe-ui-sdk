#pragma once

#include <QString>

#include "handlers/Requests/RequestValidator/DapVersionRequest.h"

class DapVersionResponse:public DapVersionRequest
{
public:
    DapVersionResponse(QObject *parent=nullptr);

    QString getVersion(const QVariantMap& a_params);
};
