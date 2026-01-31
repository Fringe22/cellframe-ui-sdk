#pragma once

#include <QString>

#include "RequestValidator/Xchange/DapXchangeAverageRequest.h"

class DapXchangeAverageResponse:public DapXchangeAverageRequest
{
public:
    DapXchangeAverageResponse(QObject *parent=nullptr);
    explicit DapXchangeAverageResponse(const OperationContext& context, QObject *parent=nullptr);

    QPair<qint64, QString> getXchangeAverage(const QVariantMap& a_params);
};
