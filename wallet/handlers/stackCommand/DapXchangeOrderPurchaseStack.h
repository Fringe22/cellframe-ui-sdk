#pragma once

#include "../DapXchangeOrderPurchase.h"
#include "DapCommandStackManager.h"

class DapXchangeOrderPurchaseStack : public DapXchangeOrderPurchase
{
public:
    DapXchangeOrderPurchaseStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapXchangeOrderPurchaseStack();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
private:
    DapCommandStackManager* m_commandManager = nullptr;
};

