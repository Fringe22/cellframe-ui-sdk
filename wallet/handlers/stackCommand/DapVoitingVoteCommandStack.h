#pragma once
#include "handlers/Transactions/NodeCommand/DapVoitingVoteCommand.h"
#include "DapCommandStackManager.h"

class DapVoitingVoteCommandStack : public DapVoitingVoteCommand
{
public:
    DapVoitingVoteCommandStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapVoitingVoteCommandStack();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
private:
    DapCommandStackManager* m_commandManager = nullptr;
};

