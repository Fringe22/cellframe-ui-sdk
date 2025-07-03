#ifndef DAPRUNCMDCOMMAND_H
#define DAPRUNCMDCOMMAND_H

#include <QProcess>

#include "DapAbstractCommand.h"

class DapRunCmdCommand : public DapAbstractCommand
{
public:
    DapRunCmdCommand(const QString &asServicename, QObject *parent = nullptr);

    /// Force stop all background operations immediately (called during shutdown)
    void forceStopAllOperations() override;

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPRUNCMDCOMMAND_H
