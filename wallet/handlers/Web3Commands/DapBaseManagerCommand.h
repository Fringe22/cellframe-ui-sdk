#pragma once

#include "DapAbstractCommand.h"
#include "Core/IManagerProvider.h"

class DapBaseManagerCommand : public DapAbstractCommand
{
public:
    DapBaseManagerCommand(const QString &asServicename, QObject* dataManager = nullptr);

protected:
    /**
     * @brief Get manager provider interface
     * Provides access to Network, Wallet, Fee managers without direct DapDataManager dependency
     */
    IManagerProvider* getManagerProvider();

private:
    IManagerProvider* m_managerProvider = nullptr;
};

