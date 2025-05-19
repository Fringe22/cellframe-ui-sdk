#pragma once

#include "DapBaseManagerCommand.h"

class DapGetListWalletManager : public DapBaseManagerCommand
{
    Q_OBJECT
public:
    DapGetListWalletManager(const QString &asServicename, QObject* dataManager = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

