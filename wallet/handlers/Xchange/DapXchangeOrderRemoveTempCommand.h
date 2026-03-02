#ifndef DAPXCHANGEORDERREMOVETEMPCOMMAND_H
#define DAPXCHANGEORDERREMOVETEMPCOMMAND_H

#include "DapAbstractCommand.h"

class DapXchangeOrderRemoveTempCommand : public DapAbstractCommand
{
public:
    DapXchangeOrderRemoveTempCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args) override;
};

#endif // DAPXCHANGEORDERREMOVETEMPCOMMAND_H


