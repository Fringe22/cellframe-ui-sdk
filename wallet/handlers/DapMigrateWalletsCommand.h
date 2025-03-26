#ifndef DAPMIGRATEWALLETSCOMMAND_H
#define DAPMIGRATEWALLETSCOMMAND_H

#include <QObject>

#include "DapAbstractCommand.h"

class DapMigrateWalletsCommand : public DapAbstractCommand
{
    Q_OBJECT
public:
    explicit DapMigrateWalletsCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

#endif // DAPMIGRATEWALLETSCOMMAND_H
