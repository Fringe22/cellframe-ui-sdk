/*
 * Authors:
 * Copyright (c) Demlabs Inc.
 * License: GNU General Public License
 */

#include "DapGetWalletInfoManager.h"
#include "WalletsManager/DapWalletsManager.h"
#include "WalletsManager/DapWalletsManagerBase.h"
#include "DapRequestBoundary.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"
#include "Response/DapWalletInfoResponse.h"
#include "Response/DapListNetworksResponse.h"

#include <QDateTime>

DapGetWalletInfoManager::DapGetWalletInfoManager(const std::string& name)
    : DapBaseManagerCommand(name)
{
}

DapJsonValue DapGetWalletInfoManager::executeCommand(const DapJsonObject& params)
{
    QVariantMap paramsMap = Dap::toQVariantMap(params);
    QString walletName = paramsMap.value(Dap::KeysParam::WALLET_NAME).toString();
    QString network = paramsMap.value(Dap::KeysParam::NETWORK_NAME).toString();

    if(walletName.isEmpty())
    {
        DapJsonObject errorObj;
        errorObj.insert(ERROR_KEY, DapJsonValue(std::string("Wallet name is required")));
        return DapJsonValue(errorObj);
    }

    auto walletManager = getManagerProvider()->getWalletManager();
    if(!walletManager)
    {
        DapJsonObject errorObj;
        errorObj.insert(ERROR_KEY, DapJsonValue(std::string("Wallet manager not available")));
        return DapJsonValue(errorObj);
    }

    QString nodeUrl = QString::fromStdString(operationContext().nodeUrl);
    if(nodeUrl.isEmpty())
    {
        nodeUrl = paramsMap.value(Dap::KeysParam::NODE_URL).toString();
    }

    // Thread-safe copy of wallets info
    auto walletsInfo = walletManager->getWalletsInfoCopy();

    if(!walletsInfo.contains(walletName))
    {
        DapJsonObject errorObj;
        errorObj.insert(ERROR_KEY, DapJsonValue(("Wallet '" + walletName + "' not found").toStdString()));
        return DapJsonValue(errorObj);
    }

    CommonWallet::WalletInfo walletInfo = walletsInfo[walletName];

    // Build networks array
    DapJsonArray networksArray;
    QString firstAddress;

    if(!network.isEmpty())
    {
        // Specific network requested
        bool hasFreshCache = walletInfo.walletInfo.contains(network)
            && !isNetworkInfoStale(walletInfo.walletInfo[network]);

        if(hasFreshCache)
        {
            const auto& netInfo = walletInfo.walletInfo[network];
            networksArray.append(DapJsonValue(buildNetworkObject(network, netInfo, walletInfo.walletSign)));
            firstAddress = netInfo.address;
        }
        else
        {
            // No data or stale - fetch from node
            DapJsonObject netObj = fetchAndUpdateNetwork(walletManager, walletInfo, network, nodeUrl);
            if(!netObj.isEmpty())
            {
                networksArray.append(DapJsonValue(netObj));
                firstAddress = QString::fromStdString(netObj.value(Dap::JsonKeys::ADDRESS).toString());
            }
        }
    }
    else
    {
        // All networks requested - get network list from node
        Dap::ParamMap netParams = {{Dap::KeysParam::NODE_URL, nodeUrl.toStdString()}};
        auto cppNetworks = DapListNetworksResponse(operationContext()).getListNetworks(netParams);
        QStringList allNetworks;
        for(const auto& n : cppNetworks)
        {
            allNetworks.append(QString::fromStdString(n));
        }

        for(const QString& net : allNetworks)
        {
            bool hasFreshCache = walletInfo.walletInfo.contains(net)
                && !isNetworkInfoStale(walletInfo.walletInfo[net]);

            if(hasFreshCache)
            {
                const auto& netInfo = walletInfo.walletInfo[net];
                networksArray.append(DapJsonValue(buildNetworkObject(net, netInfo, walletInfo.walletSign)));
                if(firstAddress.isEmpty())
                {
                    firstAddress = netInfo.address;
                }
            }
            else
            {
                DapJsonObject netObj = fetchAndUpdateNetwork(walletManager, walletInfo, net, nodeUrl);
                if(!netObj.isEmpty())
                {
                    networksArray.append(DapJsonValue(netObj));
                    if(firstAddress.isEmpty())
                    {
                        firstAddress = QString::fromStdString(netObj.value(Dap::JsonKeys::ADDRESS).toString());
                    }
                }
            }
        }
    }

    // Build result object (same format as DapGetWalletInfoCommand)
    DapJsonObject resultObj;
    resultObj.insert(Dap::JsonKeys::WALLET_NAME, DapJsonValue(walletName.toStdString()));
    resultObj.insert(Dap::JsonKeys::WALLET_ADDRESS, DapJsonValue(firstAddress.toStdString()));
    resultObj.insert(Dap::JsonKeys::NETWORK_NAME, DapJsonValue(network.toStdString()));
    resultObj.insert("networks", DapJsonValue(networksArray));

    if(!network.isEmpty() && !networksArray.isEmpty())
    {
        resultObj.insert(Dap::JsonKeys::NETWORK, networksArray.at(0));
    }

    DapJsonObject responseObj;
    responseObj.insert(RESULT_KEY, DapJsonValue(resultObj));
    return DapJsonValue(responseObj);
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

DapJsonObject DapGetWalletInfoManager::fetchAndUpdateNetwork(DapWalletsManager* walletManager,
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

    Dap::ParamMap request = {{Dap::KeysParam::WALLET_NAME, walletName.toStdString()},
                             {Dap::KeysParam::NETWORK_NAME, network.toStdString()},
                             {Dap::KeysParam::NODE_URL, nodeUrl.toStdString()}};

    if(!walletAddress.isEmpty())
    {
        request[Dap::KeysParam::WALLET_ADDRESS] = walletAddress.toStdString();
    }

    auto result = DapWalletInfoResponse(operationContext()).getWalletInfo(request);
    if(result.tokenList.empty())
    {
        qWarning() << "[DapGetWalletInfoManager] Failed to fetch wallet info for"
                   << walletName << "network:" << network;
        return DapJsonObject();
    }

    // Build CommonWallet::WalletNetworkInfo for cache update
    CommonWallet::WalletNetworkInfo netInfo;
    netInfo.network = network;
    netInfo.address = QString::fromStdString(result.address);
    netInfo.isLoad = true;
    netInfo.lastUpdated = QDateTime::currentMSecsSinceEpoch();
    for(const auto& token : result.tokenList)
    {
        CommonWallet::WalletTokensInfo ti;
        ti.tokenName = QString::fromStdString(token.token);
        ti.value = QString::fromStdString(token.coins);
        ti.datoshi = QString::fromStdString(token.datoshi);
        ti.isLoad = true;
        netInfo.networkInfo.append(ti);
    }
    walletManager->updateWalletNetworkInfo(walletName, network, netInfo);

    return buildNetworkObject(network, netInfo, QString::fromStdString(result.walletSignType));
}

DapJsonObject DapGetWalletInfoManager::buildNetworkObject(const QString& network,
                                                          const CommonWallet::WalletNetworkInfo& netInfo,
                                                          const QString& signType)
{
    DapJsonArray tokenArray;
    for(const auto& token : netInfo.networkInfo)
    {
        DapJsonObject tokenObj;
        tokenObj.insert(Dap::JsonKeys::TOKEN_NAME, DapJsonValue(token.tokenName.toStdString()));
        tokenObj.insert(Dap::JsonKeys::BALANCE, DapJsonValue(token.value.toStdString()));
        tokenObj.insert(Dap::JsonKeys::DATOSHI, DapJsonValue(token.datoshi.toStdString()));
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, DapJsonValue(token.availableCoins.toStdString()));
        tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, DapJsonValue(token.availableDatoshi.toStdString()));
        tokenArray.append(DapJsonValue(tokenObj));
    }

    DapJsonObject networkObj;
    networkObj.insert(Dap::JsonKeys::NETWORK, DapJsonValue(network.toStdString()));
    networkObj.insert(Dap::JsonKeys::ADDRESS, DapJsonValue(netInfo.address.toStdString()));
    networkObj.insert(Dap::JsonKeys::SIGN_TYPE, DapJsonValue(signType.toStdString()));
    networkObj.insert(Dap::JsonKeys::TOKENS, DapJsonValue(tokenArray));

    return networkObj;
}

REGISTER_COMMAND_READ(DapGetWalletInfoManager, "wallet")
