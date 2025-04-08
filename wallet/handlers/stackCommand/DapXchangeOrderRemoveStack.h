#pragma once

#include "handlers/Transactions/NodeCommand/DapXchangeOrderRemove.h"
#include "DapCommandStackManager.h"

class DapXchangeOrderRemoveStack : public DapXchangeOrderRemove
{
public:
    DapXchangeOrderRemoveStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapXchangeOrderRemoveStack();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
private:
    DapCommandStackManager* m_commandManager = nullptr;
};

