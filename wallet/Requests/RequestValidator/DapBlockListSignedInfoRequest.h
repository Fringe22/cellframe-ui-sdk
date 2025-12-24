#pragma once

#include <QObject>
#include <QString>
#include <QVariant>
#include <QVariantMap>

#include "DapRequestBase.h"

class DapBlockListSignedInfoRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapBlockListSignedInfoRequest(QObject *parent = nullptr);
    explicit DapBlockListSignedInfoRequest(const OperationContext& context, QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
}; 