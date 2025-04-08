#pragma once
#include "handlers/Transactions/NodeCommand/DapSrvStakeDelegateCommand.h"
#include "DapCommandStackManager.h"

class DapSrvStakeDelegateCommandStack : public DapSrvStakeDelegateCommand
{
public:
    DapSrvStakeDelegateCommandStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapSrvStakeDelegateCommandStack();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
private:
    DapCommandStackManager* m_commandManager = nullptr;
};

