#pragma once

#include <QObject>
#include "node_globals/NodeGlobals.h"
#include "DataManager/TransactionManager/DapTransactionManager.h"
#include "DataManager/NetworkManager/DapNetworksManagerBase.h"
#include "DataManager/WalletsManager/DapWalletsManagerBase.h"
#include "DataManager/FeeManager/DapFeeManagerBase.h"

#include "DataManager/NetworkManager/DapNetworksManagerLocal.h"
#include "DataManager/NetworkManager/DapNetworksManagerRemote.h"
#include "DataManager/WalletsManager/DapWalletsManager.h"
#include "DataManager/WalletsManager/DapWalletsManagerNode.h"
#include "DataManager/FeeManager/DapFeeManager.h"

class DapDataManagerController : public QObject
{
    Q_OBJECT
public:
    DapDataManagerController();

    void configureManagers(const QString &nodeMode, DapServiceControllerBase *serviceController);

    DapNetworksManagerBase* getNetworkManager() const { return m_networksManager; }
    DapWalletsManagerBase* getWalletManager() const { return m_walletsManager; }
    DapFeeManagerBase* getFeeManager() const { return m_feeManager; }
    DapTransactionManager* getTransactionManager() const { return m_transactionManager; }
    const QStringList &getNetworkList() const;
    const CommonWallet::FeeInfo& getFee(const QString& network);
    bool isFeeEmpty();

    const QPair<int,QString>& getCurrentWallet() const;
    const QString& getCurrentNetwork() const;

signals:
    void networkListChanged();
    void isConnectedChanged(bool isConnected);
private:
    DapNetworksManagerBase* m_networksManager = nullptr;
    DapWalletsManagerBase* m_walletsManager = nullptr;
    DapFeeManagerBase* m_feeManager = nullptr;
    DapTransactionManager* m_transactionManager = nullptr;
};
