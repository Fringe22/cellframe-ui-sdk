/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "DapBaseManagerCommand.h"
#include "DataManager/WalletInfo.h"

class DapWalletsManager;

/**
 * @brief Get wallet info with lazy loading and cache validation
 *
 * Returns wallet data in the same format as DapGetWalletInfoCommand.
 * Uses cached data from WalletManager when fresh, otherwise fetches
 * from node via DapWalletInfoResponse::getNetworkObject().
 * Fresh data is both returned to caller and pushed to WalletManager cache.
 *
 * For app wallets uses wallet address (from cache or local file).
 * For node wallets uses wallet name.
 *
 * Stale threshold: DapWalletsManagerBase::TIME_WALLET_INFO_UPDATE ms.
 */
class DapGetWalletInfoManager : public DapBaseManagerCommand
{
public:
    explicit DapGetWalletInfoManager(const std::string& name);

    DapJsonValue executeCommand(const DapJsonObject& params) override;

private:
    /**
     * @brief Build network JSON from cached WalletNetworkInfo
     */
    DapJsonObject buildNetworkObject(const QString& network,
                                     const CommonWallet::WalletNetworkInfo& netInfo,
                                     const QString& signType);

    /**
     * @brief Check if network info is stale or missing
     */
    bool isNetworkInfoStale(const CommonWallet::WalletNetworkInfo& netInfo) const;

    /**
     * @brief Fetch from node via getNetworkObject, update manager, return JSON
     *
     * Resolves wallet address for app wallets (from cache or local file).
     * For node wallets uses wallet name.
     */
    DapJsonObject fetchAndUpdateNetwork(DapWalletsManager* walletManager,
                                        const CommonWallet::WalletInfo& walletInfo,
                                        const QString& network,
                                        const QString& nodeUrl);

    /**
     * @brief Get wallet address for a given network
     *
     * Priority: cached address from walletInfo > local wallet file > empty.
     */
    QString resolveWalletAddress(const CommonWallet::WalletInfo& walletInfo,
                                 const QString& network) const;
};
