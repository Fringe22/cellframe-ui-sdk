#pragma once

#include <QObject>
#include "NetworkManager/DapNetworksManagerBase.h"
#include "WalletsManager/DapWalletsManager.h"
#include "FeeManager/DapFeeManagerBase.h"
#include "NotifyController/DapNotifyController.h"

class DapDataManager : public QObject
{
    Q_OBJECT
public:
    using stringCallback = std::function<QString ()>;

    DapDataManager();
    void setNotifyController(DapNotifyController* notify) { m_notifyController = notify; }
    DapNotifyController* getNotify() { return m_notifyController; }
    void updateManagersByUrl();
    void configureManagers(const QString &nodeMode, DapServiceControllerBase *serviceController,
                           const QString& priorityWalletPath, const QString &migrateWalletPath = "", const QStringList& otherWalletPath = {});

    DapNetworksManagerBase* getNetworkManager() const { return m_networksManager; }
    DapWalletsManager* getWalletManager() const { return m_walletsManager; }
    DapFeeManagerBase* getFeeManager() const { return m_feeManager; }
    const QStringList &getNetworkList() const;
    const CommonWallet::FeeInfo& getFee(const QString& network);
    bool isFeeEmpty();
    bool isFeeNetEmpty(const QString &net);

    const QPair<int,QString>& getCurrentWallet() const;
    const QString& getCurrentNetwork() const;

    void setUrlCallback(stringCallback handler) {m_urlNodeCallback = handler;}
    QString getUrlNode();

    void updateData();
    void cleareData();

    void setWalletPaths(const QString& priorityPath, const QString &migratePath = "", const QStringList& otherPath = {});
signals:
    //network
    void networkListChanged();
    void deleteNetworksSignal(const QStringList& list);
    void updateNetworkInfoSignal(const NetworkInfo& info);
    void sigUpdateItemNetLoad();
    void isConnectedChanged(bool isConnected);


private:
    QPointer<DapNotifyController> m_notifyController;

    DapNetworksManagerBase* m_networksManager = nullptr;
    DapWalletsManager* m_walletsManager = nullptr;
    DapFeeManagerBase* m_feeManager = nullptr;

    stringCallback m_urlNodeCallback = nullptr;
};
