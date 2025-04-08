#pragma once
#include "handlers/Transactions/NodeCommand/DapStakeLockHoldCommand.h"
#include "DapCommandStackManager.h"

class DapStakeLockHoldCommandStack : public DapStakeLockHoldCommand
{
public:
    DapStakeLockHoldCommandStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapStakeLockHoldCommandStack();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
private:
    DapCommandStackManager* m_commandManager = nullptr;
};

