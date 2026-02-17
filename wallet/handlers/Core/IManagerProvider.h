/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef I_MANAGER_PROVIDER_H
#define I_MANAGER_PROVIDER_H

#include <QStringList>

// Forward declarations for manager types
class DapNetworksManagerBase;
class DapWalletsManager;
class DapFeeManagerBase;

namespace CommonWallet {
    struct FeeInfo;
}

/**
 * @brief Interface for accessing data managers
 * 
 * This interface abstracts access to data managers (Network, Wallet, Fee)
 * to avoid circular dependencies between handlers and DataManager modules.
 * 
 * Commands in handlers/ depend only on this interface.
 * DapDataManager implements this interface.
 */
class IManagerProvider {
public:
    virtual ~IManagerProvider() = default;
    
    // === Network Manager ===
    virtual DapNetworksManagerBase* getNetworkManager() const = 0;
    virtual const QStringList& getNetworkList() const = 0;
    
    // === Wallet Manager ===
    virtual DapWalletsManager* getWalletManager() const = 0;
    
    // === Fee Manager ===
    virtual DapFeeManagerBase* getFeeManager() const = 0;
    virtual const CommonWallet::FeeInfo& getFee(const QString& network) = 0;
    virtual bool isFeeEmpty() = 0;
    virtual bool isFeeNetEmpty(const QString& net) = 0;
    
    // === Current Selection ===
    virtual const QPair<int, QString>& getCurrentWallet() const = 0;
    virtual const QString& getCurrentNetwork() const = 0;
};

#endif // I_MANAGER_PROVIDER_H

