#pragma once

#include "DapWalletsManagerApp.h"
#include "DapWalletsManagerNode.h"
#include "DapWalletCache.h"
#include <QMutex>

class DapWalletsManager : public DapAbstractDataManager
{
    Q_OBJECT
public:
    DapWalletsManager(DapDataManager *dataManager);
    ~DapWalletsManager();

    void createNodeManager();
    void removeNodeManager();
    void createAppManager(const QString& priorityPath, const QString &migratePath = "", const QStringList& otherPath = {});
    void removeAppManager();

    /// Initialize wallet cache. Call after managers are created.
    void initCache(const QString &dataPath);
    bool isCachedData() const { return m_isCachedData; }

    /// Switch to cached mode when node connection is lost.
    /// Keeps current data or loads from disk cache if available.
    void fallbackToCache();

    const QPair<int,QString>& getCurrentWallet() const { return m_currentWallet; }
    const QString& getCurrentNetwork() const { return m_currentNetwork; }

    const QMap<QString, CommonWallet::WalletInfo>& getWalletsInfo() const {return m_walletsInfo; }
    const CommonWallet::WalletInfo getCurrentWalletInfo() const {return m_walletsInfo.value(m_currentWallet.second);}
    const CommonWallet::WalletInfo getWalletInfo(const QString& walletName) const {return m_walletsInfo.value(walletName);}

    QString getWalletNameByAddr(const QString& addr);

    const QVariantList& getDuplicateWallets() const {return m_duplicateWallets; }

    void setCurrentWallet(const QPair<int,QString>& wallet);
    void setCurrentWallet(int index);
    void setCurrentWallet(const QString& walletName);
    void setCurrentNetwork(const QString& network);
    void removeWallet(const QString &walletName);
    void removeWalletFromDisk(const QVariantMap& walletList);

    void updateWalletInfo(const QString &walletName = "");
    void updateListWallets();

    void updateData() override;
    void cleareData() override;

    void cleareAndUpdate();
    void setWalletPaths(const QString& priorityPath, const QString &migratePath = "", const QStringList& otherPath = {});

    bool walletIsLoad(const QString &walletName) const;

    void updateAllWallets();
    void updateAllWalletsInfo();
    int getIndexWallet(const QString& walletName) const;

    bool isUpdatingAllWallets() const;

    QMap<QString, CommonWallet::WalletInfo> getWalletsInfoCopy() const;
    void updateWalletNetworkInfo(const QString& walletName, const QString& network, const CommonWallet::WalletNetworkInfo& netInfo);
signals:
    void currentNetworkChanged();
    void currentWalletChanged();
    void walletListChanged();
    void walletInfoChanged(const QString& walletName, const QString& networkName = "");
    void walletStatusChanged(const QString& wallet);
    void allWalletsInfoUpdated();
    void walletAllAddressesAssigned(const QString& walletName);
    void walletModelUpdateRequired(const QString& walletName, const QString& networkName);
    void walletConfigSaveRequired(const QString& walletName);
    void walletInfoUpdated(const QString& walletName);
    void cachedDataStateChanged(bool isCached);
    void walletRemoved(const QVariant& result);
private slots:
    void firstWalletListRespondSlot();
    void walletListChangedSlot();
    void walletInfoChangedSlot(const CommonWallet::WalletInfo &info, const QString &networkName);
    void onSubManagerAllWalletsInfoUpdated();
private:
    bool isBaseDataRespond();
    const QString getCurrentWalletManagers();
    void propagateAuthorizedWalletLists();
private:
    DapWalletsManagerApp* m_walletsApp = nullptr;
    DapWalletsManagerNode* m_walletsNode = nullptr;
    DapWalletCache* m_cache = nullptr;

    QMap<QString, CommonWallet::WalletInfo> m_walletsInfo;
    QPair<int,QString> m_currentWallet = {-1, ""};
    QString m_currentNetwork{""};

    QVariantList m_duplicateWallets;

    bool m_isBackGroundUpdate = false;
    bool m_isCachedData = false;

    mutable QMutex m_walletsInfoMutex;
};

