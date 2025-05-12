#pragma once

#include <QString>

#include "handlers/Requests/DapRequestBase.h"

class DapWalletInfoRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapWalletInfoRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
