#pragma once

#include <QObject>
#include <QString>
#include <QVariant>
#include <QVariantMap>

#include "DapRequestBase.h"

class DapBlockCountInfoRequest : public DapRequestBase
{
    Q_OBJECT
public:
    DapBlockCountInfoRequest(QObject *parent = nullptr);

    QVariant requestToNode(const QVariantMap& a_params) override;
}; 