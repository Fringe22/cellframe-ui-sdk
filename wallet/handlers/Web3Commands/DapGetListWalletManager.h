#pragma once

#include "DapBaseManagerCommand.h"

class DapGetListWalletManager : public DapBaseManagerCommand
{
public:
    DapGetListWalletManager(const QString &asServicename, QObject* parent = nullptr,  DataManagerCallback handler = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

