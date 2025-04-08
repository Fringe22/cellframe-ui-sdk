#pragma once
#include "handlers/Transactions/NodeCommand/DapStakeLockTakeCommand.h"
#include "DapCommandStackManager.h"

class DapStakeLockTakeCommandStack : public DapStakeLockTakeCommand
{
public:
    DapStakeLockTakeCommandStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapStakeLockTakeCommandStack();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
private:
    DapCommandStackManager* m_commandManager = nullptr;
};

