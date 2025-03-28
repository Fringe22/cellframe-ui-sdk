#pragma once

#include "DapAbstractCommand.h"

class DapGetWalletAddressCommand : public DapAbstractCommand
{
public:
    DapGetWalletAddressCommand(const QString &asServicename, QObject *parent = nullptr, const QString &asCliPath = QString());

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

};

