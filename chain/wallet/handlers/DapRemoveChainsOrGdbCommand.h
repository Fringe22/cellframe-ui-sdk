#ifndef DAPREMOVECHAINSORGDBCOMMAND_H
#define DAPREMOVECHAINSORGDBCOMMAND_H

#include "DapAbstractCommand.h"

class DapRemoveChainsOrGdbCommand : public DapAbstractCommand
{
public:
    DapRemoveChainsOrGdbCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

#endif // DAPREMOVECHAINSORGDBCOMMAND_H
