#pragma once

#include <QObject>
#include <QString>

#include "DapRequestBase.h"

class DapTxHistoryByTxRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapTxHistoryByTxRequest(QObject *parent = nullptr);
    explicit DapTxHistoryByTxRequest(const OperationContext& context, QObject *parent = nullptr);
    virtual ~DapTxHistoryByTxRequest() = default;

    QVariant requestToNode(const QVariantMap& a_params) override;
}; 