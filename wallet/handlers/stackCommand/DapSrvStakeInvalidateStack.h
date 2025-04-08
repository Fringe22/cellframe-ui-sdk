#pragma once
#include "handlers/Transactions/NodeCommand/DapSrvStakeInvalidate.h"
#include "DapCommandStackManager.h"

class DapSrvStakeInvalidateStack : public DapSrvStakeInvalidate
{
public:
    DapSrvStakeInvalidateStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapSrvStakeInvalidateStack();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
private:
    DapCommandStackManager* m_commandManager = nullptr;
};

