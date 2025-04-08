#pragma once

#include "handlers/Transactions/NodeCommand/DapXchangeOrderCreate.h"
#include "DapCommandStackManager.h"

class DapXchangeOrderCreateStack : public DapXchangeOrderCreate
{
public:
    DapXchangeOrderCreateStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapXchangeOrderCreateStack();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
private:
    DapCommandStackManager* m_commandManager = nullptr;
};

