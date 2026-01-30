/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#pragma once

#include "DapBaseManagerCommand.h"
#include "DataManager/WalletInfo.h"

/**
 * @brief Get wallet info from WalletManager (cached data, no node request)
 * 
 * Returns wallet data in the same format as DapGetWalletInfoCommand,
 * but retrieves data from WalletManager instead of querying the node.
 * This provides faster response for already loaded wallet data.
 */
class DapGetWalletInfoManager : public DapBaseManagerCommand
{
    Q_OBJECT
public:
    DapGetWalletInfoManager(const QString &asServicename, QObject* dataManager = nullptr);

public slots:
    QVariant respondToClient(const QVariant &args = QVariant()) override;

private:
    /**
     * @brief Build network object from WalletNetworkInfo
     * @param network Network name
     * @param netInfo Network info with address and tokens
     * @param signType Wallet signature type
     * @return JSON object with network data
     */
    QJsonObject buildNetworkObject(const QString& network,
                                   const CommonWallet::WalletNetworkInfo& netInfo,
                                   const QString& signType);
};
