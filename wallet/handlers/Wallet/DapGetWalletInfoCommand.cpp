#include "DapGetWalletInfoCommand.h"
#include "DapCoin.h"
#include "DapWalletInterface.h"
#include "Response/DapListNetworksResponse.h"
#include "Response/DapWalletInfoResponse.h"
#include "Factory/CommandRegistration.h"
#include "DapRequestBoundary.h"

DapGetWalletInfoCommand::DapGetWalletInfoCommand(const QString &asServicename, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
{
}

QVariant DapGetWalletInfoCommand::respondToClient(const QVariant &args)
{
    // Check if shutting down before starting any operations
    if(isShuttingDown())
    {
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
    QString nodeUrl = QString::fromStdString(m_opContext.nodeUrl);
    if (nodeUrl.isEmpty()) {
        nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();
    }
    
    auto getNetworkObject = [this, &nodeUrl](const QString& walletName, const QString& walletAddress, const QString& network) -> QJsonObject
    {
        Dap::ParamMap request = {{Dap::KeysParam::WALLET_NAME, walletName.toStdString()}
                                ,{Dap::KeysParam::WALLET_ADDRESS, walletAddress.toStdString()}
                                ,{Dap::KeysParam::NETWORK_NAME, network.toStdString()}
                               ,{Dap::KeysParam::NODE_URL, nodeUrl.toStdString()}};
        auto result = DapWalletInfoResponse().getWalletInfo(request);
        QString walletAddr = walletAddress.isEmpty() ? QString::fromStdString(result.address) : walletAddress;
        QJsonArray tokenArray;
        for(const auto& token: result.tokenList)
        {
            QJsonObject tokenObj;
            QString qToken = QString::fromStdString(token.token);
            QString qCoins = QString::fromStdString(token.coins);
            QString qDatoshi = QString::fromStdString(token.datoshi);
            tokenObj.insert(Dap::JsonKeys::TOKEN_NAME, qToken);
            tokenObj.insert(Dap::JsonKeys::BALANCE, qCoins);
            tokenObj.insert(Dap::JsonKeys::DATOSHI, qDatoshi);
            tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, "");
            tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, "");
            QString availableDatoshi, availableCoins;
            if(getAvailableBalance(walletAddr, qDatoshi,
                                    qToken, availableDatoshi, availableCoins))
            {
                tokenObj.insert(Dap::JsonKeys::AVAILABLE_COINS, availableCoins);
                tokenObj.insert(Dap::JsonKeys::AVAILABLE_DATOSHI, availableDatoshi);
            }
            tokenArray.append(tokenObj);
        }
        QJsonObject networkObj;
        networkObj.insert(Dap::JsonKeys::TOKENS, tokenArray);
        networkObj.insert(Dap::JsonKeys::ADDRESS, QString::fromStdString(result.address));
        networkObj.insert(Dap::JsonKeys::NETWORK, network);
        networkObj.insert(Dap::JsonKeys::SIGN_TYPE, QString::fromStdString(result.walletSignType));
        return networkObj;
    };
    
    // Build result object
    QJsonObject resultObj;
    resultObj.insert(Dap::JsonKeys::WALLET_NAME, walletName);
    resultObj.insert(Dap::JsonKeys::WALLET_ADDRESS, walletAddr);
    resultObj.insert(Dap::JsonKeys::NETWORK_NAME, network);
    
    // UI mode: specific network requested - use walletAddr directly (like backup version)
    if(!network.isEmpty())
    {
        // Single network request (UI mode)
        auto networkObj = getNetworkObject(walletName, walletAddr, network);
        resultObj.insert(Dap::JsonKeys::NETWORK, networkObj);
        
        // Also include in networks array for consistency
        QJsonArray networksArray;
        networksArray.append(networkObj);
        resultObj.insert("networks", networksArray);
    }
    else
    {
        // Web3 mode: query all networks
        QJsonArray networksArray;
        Dap::ParamMap netParams = {{Dap::KeysParam::NODE_URL, nodeUrl.toStdString()}};
        QStringList allNetworks;
        {
            auto networks = DapListNetworksResponse().getListNetworks(netParams);
            for(const auto& n : networks)
                allNetworks.append(QString::fromStdString(n));
        }
        
        // Get wallet path for app wallets
        QString path = params.value(Dap::KeysParam::WALLET_PATH).toString();
        if(path.isEmpty())
        {
            path = getWalletPath(walletName);
        }
        
        if(path.isEmpty() || isNodeWallet(walletName))
        {
            // Node wallet - query by wallet name (no local address)
            for(const QString& net : allNetworks)
            {
                auto netObj = getNetworkObject(walletName, "", net);
                networksArray.append(netObj);
            }
        }
        else
        {
            // App wallet - get address from local file
            unsigned int res = 0;
            for(const QString& net : allNetworks)
            {
                QString address = QString::fromStdString(DapWalletInterface::getWalletAddress(walletName.toStdString(), path.toStdString(), net.toStdString(), res));
                if(address.isEmpty())
                {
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
    Q_UNUSED(walletName)
    // Base implementation returns empty - no wallet manager available
    // Override in full wallet command for CommandRouter integration
    return QString();
}

bool DapGetWalletInfoCommand::isNodeWallet(const QString& walletName)
{
    Q_UNUSED(walletName)
    // Base implementation returns false - assume app wallet
    // Override in full wallet command for CommandRouter integration
    return false;
}

REGISTER_COMMAND_READ(DapGetWalletInfoCommand, "wallet")
