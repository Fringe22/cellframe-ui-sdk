#pragma once

#include "handlers/Transactions/NodeCommand/DapTXCondCreateCommand.h"
#include "DapCommandStackManager.h"

class DapTXCondCreateCommandStack : public DapTXCondCreateCommand
{
public:
    DapTXCondCreateCommandStack(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());
    ~DapTXCondCreateCommandStack();
public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
private:
    DapCommandStackManager* m_commandManager = nullptr;
};

