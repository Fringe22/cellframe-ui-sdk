#pragma once

#include "DapAbstractCommand.h"

class DapGetListWalletsByPathCommand : public DapAbstractCommand
{
public:   
    DapGetListWalletsByPathCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};
