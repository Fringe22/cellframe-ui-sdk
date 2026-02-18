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

    QString nodeUrl = QString::fromStdString(m_opContext.nodeUrl);
    if(nodeUrl.isEmpty())
    {
        nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();
    }

    // Thread-safe copy of wallets info
    auto walletsInfo = walletManager->getWalletsInfoCopy();

    if(!walletsInfo.contains(walletName))
    {
        QJsonObject errorObj;
        errorObj.insert(ERROR_KEY, QString("Wallet '%1' not found").arg(walletName));
        return QJsonDocument(errorObj).toJson();
    }

    CommonWallet::WalletInfo walletInfo = walletsInfo[walletName];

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
        Dap::ParamMap netParams = {{Dap::KeysParam::NODE_URL, nodeUrl.toStdString()}};
        auto cppNetworks = DapListNetworksResponse(operationContext()).getListNetworks(netParams);
        QStringList allNetworks;
        for(const auto& n : cppNetworks)
            allNetworks.append(QString::fromStdString(n));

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

    Dap::ParamMap request = {{Dap::KeysParam::WALLET_NAME, walletName.toStdString()}
                            ,{Dap::KeysParam::NETWORK_NAME, network.toStdString()}
                            ,{Dap::KeysParam::NODE_URL, nodeUrl.toStdString()}};

    if(!walletAddress.isEmpty())
    {
        request[Dap::KeysParam::WALLET_ADDRESS] = walletAddress.toStdString();
    }

    auto result = DapWalletInfoResponse(operationContext()).getWalletInfo(request);
    if(result.tokenList.empty())
    {
        qWarning() << "[DapGetWalletInfoManager] Failed to fetch wallet info for"
                   << walletName << "network:" << network;
        return QJsonObject();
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
