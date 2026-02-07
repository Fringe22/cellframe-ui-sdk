/*
 * Authors:
 * Copyright (c) Demlabs Inc.
 * License: GNU General Public License
 */

#include "DapGetWalletInfoManager.h"
#include "WalletsManager/DapWalletsManager.h"
#include "WalletsManager/DapWalletsManagerBase.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"
#include "Response/DapWalletInfoResponse.h"
#include "Response/DapListNetworksResponse.h"

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDateTime>

DapGetWalletInfoManager::DapGetWalletInfoManager(const QString &asServicename, QObject *dataManager)
    : DapBaseManagerCommand(asServicename, dataManager)
{
}

QVariant DapGetWalletInfoManager::respondToClient(const QVariant &args)
{
    DapAbstractCommand::respondToClient(args);

    QVariantMap params = args.toMap();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();

    if(walletName.isEmpty())
    {
        QJsonObject errorObj;
        errorObj.insert(ERROR_KEY, QString("Wallet name is required"));
        return QJsonDocument(errorObj).toJson();
    }

    auto walletManager = getManagerProvider()->getWalletManager();
    if(!walletManager)
    {
        QJsonObject errorObj;
        errorObj.insert(ERROR_KEY, QString("Wallet manager not available"));
        return QJsonDocument(errorObj).toJson();
    }

    QString nodeUrl = m_opContext.nodeUrl;
    if(nodeUrl.isEmpty())
    {
        nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();
    }

    // Thread-safe copy of wallets info
    auto walletsInfo = walletManager->getWalletsInfoCopy();

    // Get wallet info (may be empty if wallet list not loaded yet)
    CommonWallet::WalletInfo walletInfo;
    if(walletsInfo.contains(walletName))
    {
        walletInfo = walletsInfo[walletName];
    }
    else
    {
        // Wallet not in manager yet - create minimal info for fetch
        walletInfo.walletName = walletName;
    }

    // Build networks array
    QJsonArray networksArray;
    QString firstAddress;

    if(!network.isEmpty())
    {
        // Specific network requested
        bool hasFreshCache = walletInfo.walletInfo.contains(network)
            && !isNetworkInfoStale(walletInfo.walletInfo[network]);

        if(hasFreshCache)
        {
            const auto& netInfo = walletInfo.walletInfo[network];
            networksArray.append(buildNetworkObject(network, netInfo, walletInfo.walletSign));
            firstAddress = netInfo.address;
        }
        else
        {
            // No data or stale - fetch from node
            QJsonObject netObj = fetchAndUpdateNetwork(walletManager, walletInfo, network, nodeUrl);
            if(!netObj.isEmpty())
            {
                networksArray.append(netObj);
                firstAddress = netObj.value(Dap::JsonKeys::ADDRESS).toString();
            }
        }
    }
    else
    {
        // All networks requested - get network list from node
        QVariantMap netParams = {{Dap::KeysParam::NODE_URL, nodeUrl}};
        QStringList allNetworks = DapListNetworksResponse(operationContext()).getListNetworks(netParams);

        for(const QString& net : allNetworks)
        {
            bool hasFreshCache = walletInfo.walletInfo.contains(net)
                && !isNetworkInfoStale(walletInfo.walletInfo[net]);

            if(hasFreshCache)
            {
                const auto& netInfo = walletInfo.walletInfo[net];
                networksArray.append(buildNetworkObject(net, netInfo, walletInfo.walletSign));
                if(firstAddress.isEmpty())
                {
                    firstAddress = netInfo.address;
                }
            }
            else
            {
                QJsonObject netObj = fetchAndUpdateNetwork(walletManager, walletInfo, net, nodeUrl);
                if(!netObj.isEmpty())
                {
                    networksArray.append(netObj);
                    if(firstAddress.isEmpty())
                    {
                        firstAddress = netObj.value(Dap::JsonKeys::ADDRESS).toString();
                    }
                }
            }
        }
    }

    // Build result object (same format as DapGetWalletInfoCommand)
    QJsonObject resultObj;
    resultObj.insert(Dap::JsonKeys::WALLET_NAME, walletName);
    resultObj.insert(Dap::JsonKeys::WALLET_ADDRESS, firstAddress);
    resultObj.insert(Dap::JsonKeys::NETWORK_NAME, network);
    resultObj.insert("networks", networksArray);

    if(!network.isEmpty() && !networksArray.isEmpty())
    {
        resultObj.insert(Dap::JsonKeys::NETWORK, networksArray.first());
    }

    QJsonObject responseObj;
    responseObj.insert(RESULT_KEY, resultObj);

    return QJsonDocument(responseObj).toJson();
}

bool DapGetWalletInfoManager::isNetworkInfoStale(const CommonWallet::WalletNetworkInfo& netInfo) const
{
    if(netInfo.lastUpdated == 0 || !netInfo.isLoad)
    {
        return true;
    }
    qint64 elapsed = QDateTime::currentMSecsSinceEpoch() - netInfo.lastUpdated;
    return elapsed >= DapWalletsManagerBase::TIME_WALLET_INFO_UPDATE;
}

QString DapGetWalletInfoManager::resolveWalletAddress(const CommonWallet::WalletInfo& walletInfo,
                                                       const QString& network) const
{
    if(walletInfo.walletInfo.contains(network))
    {
        const QString& addr = walletInfo.walletInfo[network].address;
        if(!addr.isEmpty())
        {
            return addr;
        }
    }

    // App wallet addresses are already loaded by WalletsManagerApp::updateAddressWallets()
    for(auto it = walletInfo.walletInfo.begin(); it != walletInfo.walletInfo.end(); ++it)
    {
        if(!it.value().address.isEmpty())
        {
            return it.value().address;
        }
    }

    return QString();
}

QJsonObject DapGetWalletInfoManager::fetchAndUpdateNetwork(DapWalletsManager* walletManager,
                                                            const CommonWallet::WalletInfo& walletInfo,
                                                            const QString& network,
                                                            const QString& nodeUrl)
{
    QString walletName = walletInfo.walletName;

    // Resolve address: prefer address for app wallets, name for node wallets
    QString walletAddress = resolveWalletAddress(walletInfo, network);

    qDebug() << "[DapGetWalletInfoManager] Fetching fresh data for wallet:" << walletName
             << "network:" << network
             << "address:" << (walletAddress.isEmpty() ? "by-name" : walletAddress);

    QVariantMap request = {{Dap::KeysParam::WALLET_NAME, walletName}
                            ,{Dap::KeysParam::NETWORK_NAME, network}
                            ,{Dap::KeysParam::NODE_URL, nodeUrl}};

    // Use address if available, otherwise fall back to wallet name (node wallets)
    if(!walletAddress.isEmpty())
    {
        request.insert(Dap::KeysParam::WALLET_ADDRESS, walletAddress);
    }

    auto fetchResult = DapWalletInfoResponse(operationContext()).getNetworkObject(request);
    if(!fetchResult.success)
    {
        qWarning() << "[DapGetWalletInfoManager] Failed to fetch wallet info for"
                   << walletName << "network:" << network;
        return QJsonObject();
    }

    // Update manager cache (thread-safe via QMutex in updateWalletNetworkInfo)
    walletManager->updateWalletNetworkInfo(walletName, network, fetchResult.networkInfo);

    return fetchResult.networkJsonObject;
}

QJsonObject DapGetWalletInfoManager::buildNetworkObject(const QString& network,
                                                         const CommonWallet::WalletNetworkInfo& netInfo,
                                                         const QString& signType)
{
    QJsonArray tokenArray;
    for(const auto& token : netInfo.networkInfo)
    {
        QJsonObject tokenObj;
        tokenObj.insert(Dap::JsonKeys::TOKEN_NAME, token.tokenName);
        tokenObj.insert(Dap::JsonKeys::BALANCE, token.value);
        tokenObj.insert(Dap::JsonKeys::DATOSHI, token.datoshi);
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, token.availableCoins);
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, token.availableDatoshi);
        tokenArray.append(tokenObj);
    }

    QJsonObject networkObj;
    networkObj.insert(Dap::JsonKeys::NETWORK, network);
    networkObj.insert(Dap::JsonKeys::ADDRESS, netInfo.address);
    networkObj.insert(Dap::JsonKeys::SIGN_TYPE, signType);
    networkObj.insert(Dap::JsonKeys::TOKENS, tokenArray);

    return networkObj;
}

REGISTER_COMMAND_READ(DapGetWalletInfoManager, "wallet")
