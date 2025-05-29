#pragma once

#include <QString>

#include "DapRequestBase.h"

class DapConvertWalletRequest:public DapRequestBase
{
    Q_OBJECT
public:
    DapConvertWalletRequest(QObject *parent=nullptr);

    QVariant requestToNode(const QVariantMap& a_parasms) override;
};
