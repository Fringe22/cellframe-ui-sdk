#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapWalletAcitiveDeactiveRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapWalletAcitiveDeactiveRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
