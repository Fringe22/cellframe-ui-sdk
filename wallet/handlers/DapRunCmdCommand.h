#ifndef DAPRUNCMDCOMMAND_H
#define DAPRUNCMDCOMMAND_H

#include <QProcess>

#include "DapAbstractCommand.h"

class DapRunCmdCommand : public DapAbstractCommand
{
public:
    DapRunCmdCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPRUNCMDCOMMAND_H
