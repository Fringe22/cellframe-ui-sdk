#pragma once

#include "DapAbstractCommand.h"
#include "Core/IManagerProvider.h"

/**
 * @brief Base class for commands that need access to managers
 * 
 * Provides access to IManagerProvider (wallets, networks, fees) via CommandRouter.
 * No need to pass helper/dataManager through constructor - it's obtained automatically.
 */
class DapBaseManagerCommand : public DapAbstractCommand
{
public:
    DapBaseManagerCommand(const QString &asServicename, QObject* parent = nullptr);

protected:
    /**
     * @brief Get manager provider interface
     * 
     * Provides access to Network, Wallet, Fee managers via CommandRouter singleton.
     * CommandRouter must be initialized before calling this method.
     */
    IManagerProvider* getManagerProvider();
};

