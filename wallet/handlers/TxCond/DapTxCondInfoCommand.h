#ifndef DAPTXCONDINFOCOMMAND_H
#define DAPTXCONDINFOCOMMAND_H

#include <QObject>
#include "DapAbstractCommand.h"

class DapTxCondInfoCommand : public DapAbstractCommand
{
    Q_OBJECT
public:
    explicit DapTxCondInfoCommand(const QString &asServiceName, QObject *parent = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPTXCONDINFOCOMMAND_H
