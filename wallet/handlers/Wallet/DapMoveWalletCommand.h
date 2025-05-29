#pragma once

#include "DapAbstractCommand.h"

class DapMoveWalletCommand : public DapAbstractCommand
{
public:

    explicit DapMoveWalletCommand(const QString &asServicename, QObject *parent = nullptr);

public slots:

    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    QString getWalletsDir();
};

