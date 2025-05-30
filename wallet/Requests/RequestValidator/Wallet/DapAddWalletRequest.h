#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapAddWalletRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapAddWalletRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
