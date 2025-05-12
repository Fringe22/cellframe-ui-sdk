#pragma once

#include <QString>

#include "handlers/Requests/RequestValidator/Xchange/DapXchangeAverageRequest.h"

class DapXchangeAverageResponse:public DapXchangeAverageRequest
{
public:
    DapXchangeAverageResponse(QObject *parent=nullptr);

    QPair<qint64, QString> getXchangeAverage(const QVariantMap& a_params);
};
