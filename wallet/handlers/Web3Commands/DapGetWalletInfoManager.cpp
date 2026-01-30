/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapGetWalletInfoManager.h"
#include "WalletsManager/DapWalletsManager.h"
#include "Factory/CommandRegistration.h"
#include "Helpers/CommandKeys.h"

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QEventLoop>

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

    // Validate wallet name
    if(walletName.isEmpty())
    {
        QJsonObject errorObj;
        errorObj.insert(ERROR_KEY, QString("Wallet name is required"));
        return QJsonDocument(errorObj).toJson();
    }

    // Get wallet info from manager
    auto walletManager = getManagerProvider()->getWalletManager();
    if(!walletManager)
    {
        QJsonObject errorObj;
        errorObj.insert(ERROR_KEY, QString("Wallet manager not available"));
        return QJsonDocument(errorObj).toJson();
    }

    // Wait for background update to complete if in progress
    // Connect first, then check flag to avoid race condition
    QEventLoop loop;
    QMetaObject::Connection conn = QObject::connect(walletManager, &DapWalletsManager::allWalletsInfoUpdated,
                                                     &loop, &QEventLoop::quit);
    if(walletManager->isUpdatingAllWallets())
    {
        qDebug() << "[DapGetWalletInfoManager] Waiting for wallet update to complete...";
        loop.exec();
        qDebug() << "[DapGetWalletInfoManager] Wallet update completed, continuing";
    }
    QObject::disconnect(conn);

    auto walletsInfo = walletManager->getWalletsInfo();
    if(!walletsInfo.contains(walletName))
    {
        QJsonObject errorObj;
        errorObj.insert(ERROR_KEY, QString("Wallet '%1' not found").arg(walletName));
        return QJsonDocument(errorObj).toJson();
    }

    const auto& walletInfo = walletsInfo[walletName];

    // Build networks array
    QJsonArray networksArray;
    QString firstAddress;

    if(!network.isEmpty())
    {
        // Specific network requested
        if(walletInfo.walletInfo.contains(network))
        {
            const auto& netInfo = walletInfo.walletInfo[network];
            networksArray.append(buildNetworkObject(network, netInfo, walletInfo.walletSign));
            firstAddress = netInfo.address;
        }
    }
    else
    {
        // Return all networks
        for(auto it = walletInfo.walletInfo.begin(); it != walletInfo.walletInfo.end(); ++it)
        {
            networksArray.append(buildNetworkObject(it.key(), it.value(), walletInfo.walletSign));
            if(firstAddress.isEmpty())
            {
                firstAddress = it.value().address;
            }
        }
    }

    // Build result object (same format as DapGetWalletInfoCommand)
    QJsonObject resultObj;
    resultObj.insert(Dap::JsonKeys::WALLET_NAME, walletName);
    resultObj.insert(Dap::JsonKeys::WALLET_ADDRESS, firstAddress);
    resultObj.insert(Dap::JsonKeys::NETWORK_NAME, network);
    resultObj.insert("networks", networksArray);

    // If specific network requested, also include single network object for compatibility
    if(!network.isEmpty() && !networksArray.isEmpty())
    {
        resultObj.insert(Dap::JsonKeys::NETWORK, networksArray.first());
    }

    QJsonObject responseObj;
    responseObj.insert(RESULT_KEY, resultObj);

    return QJsonDocument(responseObj).toJson();
}

QJsonObject DapGetWalletInfoManager::buildNetworkObject(const QString& network,
                                                         const CommonWallet::WalletNetworkInfo& netInfo,
                                                         const QString& signType)
{
    // Build tokens array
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

    // Build network object
    QJsonObject networkObj;
    networkObj.insert(Dap::JsonKeys::NETWORK, network);
    networkObj.insert(Dap::JsonKeys::ADDRESS, netInfo.address);
    networkObj.insert(Dap::JsonKeys::SIGN_TYPE, signType);
    networkObj.insert(Dap::JsonKeys::TOKENS, tokenArray);

    return networkObj;
}

REGISTER_COMMAND_READ(DapGetWalletInfoManager, "wallet")
