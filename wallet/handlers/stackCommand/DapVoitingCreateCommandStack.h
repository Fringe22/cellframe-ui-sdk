#pragma once
#include "handlers/Transactions/NodeCommand/DapVoitingCreateCommand.h"
#include "DapCommandStackManager.h"

class DapVoitingCreateCommandStack : public DapVoitingCreateCommand
{
public:
    DapVoitingCreateCommandStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapVoitingCreateCommandStack();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
private:
    DapCommandStackManager* m_commandManager = nullptr;
};

