#ifndef DAPTXCONDLISTCOMMAND_H
#define DAPTXCONDLISTCOMMAND_H

#include <QObject>
#include "DapAbstractCommand.h"

class DapTxCondListCommand : public DapAbstractCommand
{
    Q_OBJECT
public:
    explicit DapTxCondListCommand(const QString &asServiceName, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPTXCONDLISTCOMMAND_H
