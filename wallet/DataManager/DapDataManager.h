#pragma once

#include <QObject>
#include "node_globals/NodeGlobals.h"
#include "DataManager/TransactionManager/DapTransactionManager.h"
#include "DataManager/NetworkManager/DapNetworksManagerBase.h"
#include "DataManager/WalletsManager/DapWalletsManager.h"
#include "DataManager/FeeManager/DapFeeManagerBase.h"

class DapDataManager : public QObject
{
    Q_OBJECT
public:
    using stringCallback = std::function<QString ()>;

    DapDataManager();

    void configureManagers(const QString &nodeMode, DapServiceControllerBase *serviceController);

    DapNetworksManagerBase* getNetworkManager() const { return m_networksManager; }
    DapWalletsManager* getWalletManager() const { return m_walletsManager; }
    DapFeeManagerBase* getFeeManager() const { return m_feeManager; }
    DapTransactionManager* getTransactionManager() const { return m_transactionManager; }
    const QStringList &getNetworkList() const;
    const CommonWallet::FeeInfo& getFee(const QString& network);
    bool isFeeEmpty();

    const QPair<int,QString>& getCurrentWallet() const;
    const QString& getCurrentNetwork() const;

    void setUrlCallback(stringCallback handler) {m_urlNodeCallback = handler;}
    QString getUrlNode();

    void updateData();
    void cleareData();
signals:
    void networkListChanged();
    void isConnectedChanged(bool isConnected);
private:
    DapNetworksManagerBase* m_networksManager = nullptr;
    DapWalletsManager* m_walletsManager = nullptr;
    DapFeeManagerBase* m_feeManager = nullptr;
    DapTransactionManager* m_transactionManager = nullptr;

    stringCallback m_urlNodeCallback = nullptr;
};
