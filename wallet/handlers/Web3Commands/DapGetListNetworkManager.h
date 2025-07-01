#pragma once

#include "DapBaseManagerCommand.h"

class DapGetListNetworkManager : public DapBaseManagerCommand
{
public:
    DapGetListNetworkManager(const QString &asServicename, QObject* dataManager = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;
};

