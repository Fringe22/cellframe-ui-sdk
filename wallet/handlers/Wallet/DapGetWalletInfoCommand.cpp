#include "DapGetWalletInfoCommand.h"
#include "DapCoin.h"
#include "DapWalletInterface.h"
#include "Response/DapListNetworksResponse.h"
#include "Response/DapWalletInfoResponse.h"
#include "DataManager/WalletsManager/DapWalletsManager.h"
#include "DapTransactionQueueController.h"
#include "Factory/CommandRegistration.h"
#include "Core/IManagerProvider.h"

DapGetWalletInfoCommand::DapGetWalletInfoCommand(const QString &asServicename, QObject *helper, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
    , m_queueController(qobject_cast<DapTransactionQueueController*>(helper))
{
    // Note: IManagerProvider is accessed via getManagerProvider() from base class
    // No need to store DataManager - CommandRouter singleton provides it
}

QVariant DapGetWalletInfoCommand::respondToClient(const QVariant &args)
{
    // Check if shutting down before starting any operations
    if (isShuttingDown()) {
        qWarning() << "[" << getName() << "] Aborting respondToClient - application is shutting down";
        QJsonObject errorObj;
        errorObj.insert(ERROR_KEY, QString("Wallet info request aborted - application shutting down"));
        return QJsonDocument(errorObj).toJson();
    }

    DapAbstractCommand::respondToClient(args);
    QVariantMap params = args.toMap();
    QString network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
    QString walletName = params.value(Dap::KeysParam::WALLET_NAME).toString();
    QString walletAddr = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
    
    // Get nodeUrl from operation context (filled during routing) or params
    QString nodeUrl = m_opContext.nodeUrl;
    if (nodeUrl.isEmpty()) {
        nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();
    }
    
    auto getNetworkObject = [this, &nodeUrl](const QString& walletName, const QString& walletAddress, const QString& network) -> QJsonObject
    {
        QVariantMap request = {{Dap::KeysParam::WALLET_NAME, walletName}
                                ,{Dap::KeysParam::WALLET_ADDRESS, walletAddress}
                                ,{Dap::KeysParam::NETWORK_NAME, network}
                               ,{Dap::KeysParam::NODE_URL, nodeUrl}};
        auto result = DapWalletInfoResponse().getWalletInfo(request);
        QString walletAddr = walletAddress.isEmpty() ? result.address : walletAddress;
        QJsonArray tokenArray;
        for(const auto& token: result.tokenList)
        {
            QJsonObject tokenObj;
            tokenObj.insert(Dap::JsonKeys::TOKEN_NAME, token.token );
            tokenObj.insert(Dap::JsonKeys::BALANCE, token.coins);
            tokenObj.insert(Dap::JsonKeys::DATOSHI, token.datoshi);
            tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, "");
            tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, "");
            QString availableDatoshi, availableCoins;
            if(getAvailableBalance(walletAddr, token.datoshi,
                                    token.token, availableDatoshi, availableCoins))
            {
                tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, availableCoins);
                tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, availableDatoshi);
            }
            tokenArray.append(tokenObj);
        }
        QJsonObject networkObj;
        networkObj.insert(Dap::JsonKeys::TOKENS, tokenArray);
        networkObj.insert(Dap::JsonKeys::ADDRESS, result.address);
        networkObj.insert(Dap::JsonKeys::NETWORK, network);
        networkObj.insert(Dap::JsonKeys::SIGN_TYPE, result.walletSignType);
        return networkObj;
    };
    
    // Build result object
    QJsonObject resultObj;
    resultObj.insert(Dap::JsonKeys::WALLET_NAME, walletName);
    resultObj.insert(Dap::JsonKeys::WALLET_ADDRESS, walletAddr);
    resultObj.insert(Dap::JsonKeys::NETWORK_NAME, network);
    
    // UI mode: specific network requested - use walletAddr directly (like backup version)
    if (!network.isEmpty()) {
        // Single network request (UI mode)
        auto networkObj = getNetworkObject(walletName, walletAddr, network);
        resultObj.insert(Dap::JsonKeys::NETWORK, networkObj);
        
        // Also include in networks array for consistency
        QJsonArray networksArray;
        networksArray.append(networkObj);
        resultObj.insert("networks", networksArray);
    } else {
        // Web3 mode: query all networks
        QJsonArray networksArray;
        QVariantMap netParams = {{Dap::KeysParam::NODE_URL, nodeUrl}};
        QStringList allNetworks = DapListNetworksResponse().getListNetworks(netParams);
        
        // Get wallet path for app wallets
        QString path = params.value(Dap::KeysParam::WALLET_PATH).toString();
        if (path.isEmpty()) {
            path = getWalletPath(walletName);
        }
        
        if (path.isEmpty() || isNodeWallet(walletName)) {
            // Node wallet - query by wallet name (no local address)
            for (const QString& net : allNetworks) {
                auto netObj = getNetworkObject(walletName, "", net);
                networksArray.append(netObj);
            }
        } else {
            // App wallet - get address from local file
            unsigned int res = 0;
            for (const QString& net : allNetworks) {
                QString address = DapWalletInterface::getWalletAddress(walletName, path, net, res);
                if (address.isEmpty()) {
                    continue;
                }
                auto netObj = getNetworkObject(walletName, address, net);
                networksArray.append(netObj);
            }
        }
        resultObj.insert("networks", networksArray);
    }
    
    QJsonDocument resultDoc;
    resultDoc.setObject(QJsonObject({{RESULT_KEY, resultObj}}));
    return resultDoc.toJson();
}

bool DapGetWalletInfoCommand::getAvailableBalance(const QString& walletAddr, const QString& datoshi, const QString& ticker,
                                                  QString& availableDatoshi, QString& availableCoins)
{
    Q_UNUSED(walletAddr)
    Q_UNUSED(datoshi)
    Q_UNUSED(ticker)
    Q_UNUSED(availableDatoshi)
    Q_UNUSED(availableCoins)
    // Base implementation does not support queue-aware balance calculation
    // Override in DapGetWalletInfoQueueCommand for queue support
    return false;
}

void DapGetWalletInfoCommand::forceStopAllOperations()
{
    // Force stop all background operations immediately during shutdown
    DapAbstractCommand::forceStopAllOperations();
}

QString DapGetWalletInfoCommand::getWalletPath(const QString& walletName)
{
    // Use IManagerProvider from base class (via CommandRouter singleton)
    IManagerProvider* provider = getManagerProvider();
    if (!provider) {
        qWarning() << "[" << getName() << "] No IManagerProvider available for getWalletPath";
        return QString();
    }
    
    auto* wm = provider->getWalletManager();
    if (!wm) {
        return QString();
    }
    
    const auto& walletsInfo = wm->getWalletsInfo();
    if (!walletsInfo.contains(walletName)) {
        return QString();
    }
    
    return walletsInfo.value(walletName).path;
}

bool DapGetWalletInfoCommand::isNodeWallet(const QString& walletName)
{
    // Use IManagerProvider from base class (via CommandRouter singleton)
    IManagerProvider* provider = getManagerProvider();
    if (!provider) {
        qWarning() << "[" << getName() << "] No IManagerProvider available for isNodeWallet";
        return false;  // Assume app wallet if no IManagerProvider
    }
    
    auto* wm = provider->getWalletManager();
    if (!wm) {
        return false;
    }
    
    const auto& walletsInfo = wm->getWalletsInfo();
    if (!walletsInfo.contains(walletName)) {
        return false;
    }
    
    return walletsInfo.value(walletName).isNodeWallet;
}

REGISTER_COMMAND_READ(DapGetWalletInfoCommand, "wallet")
