#include "DapGetWalletInfoCommand.h"
#include "DapCoin.h"
#include "DapWalletInterface.h"
#include "Response/DapListNetworksResponse.h"
#include "Response/DapWalletInfoResponse.h"
#include "DataManager/DapDataManager.h"
#include "DataManager/WalletsManager/DapWalletsManager.h"
#include "DapTransactionQueueController.h"
#include "Factory/CommandRegistration.h"

DapGetWalletInfoCommand::DapGetWalletInfoCommand(const QString &asServicename, QObject *helper, QObject *parent)
    : DapAbstractCommand(asServicename, parent)
    , m_queueController(qobject_cast<DapTransactionQueueController*>(helper))
    , m_dataManager(qobject_cast<DapDataManager*>(helper))
{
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
    QString nodeUrl = params.value(Dap::KeysParam::NODE_URL).toString();
    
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
    
    QJsonObject walletObj;
    walletObj.insert(Dap::JsonKeys::WALLET_NAME, walletName);
    walletObj.insert(Dap::JsonKeys::WALLET_ADDRESS, walletAddr);
    walletObj.insert(Dap::JsonKeys::NETWORK_NAME, network);
    auto networkObj = getNetworkObject(walletName, walletAddr, network);
    walletObj.insert(Dap::JsonKeys::NETWORK, networkObj);

    QJsonDocument resultDoc;
    resultDoc.setObject(QJsonObject({{RESULT_KEY, walletObj}}));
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

QString DapGetWalletInfoCommand::getWalletPath(const QString& walletName) const
{
    if (!m_dataManager) {
        return QString();
    }
    
    auto* wm = m_dataManager->getWalletManager();
    if (!wm) {
        return QString();
    }
    
    const auto& walletsInfo = wm->getWalletsInfo();
    if (!walletsInfo.contains(walletName)) {
        return QString();
    }
    
    return walletsInfo.value(walletName).path;
}

bool DapGetWalletInfoCommand::isNodeWallet(const QString& walletName) const
{
    if (!m_dataManager) {
        return false;  // Assume app wallet if no DataManager
    }
    
    auto* wm = m_dataManager->getWalletManager();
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
