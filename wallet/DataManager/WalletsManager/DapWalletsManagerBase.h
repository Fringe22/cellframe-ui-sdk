#pragma once

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include "Helpers/CommandKeys.h"
#include "Helpers/DapCommonMethods.h"
#include "DataManager/DapAbstractDataManager.h"
#include "DataManager/WalletInfo.h"
class DapWalletsManagerBase : public DapAbstractDataManager
{
    Q_OBJECT
public:
    DapWalletsManagerBase(DapDataManager *dataManager);
     
    void setCurrentNetwork(const QString& network);

    virtual void startRequest() {};
    const QMap<QString, CommonWallet::WalletInfo>& getWalletsInfo() const {return m_walletsInfo; }
    const QVariantList& getDuplicateWallets() const {return m_duplicateWallets; }

    virtual void updateInfoWallets(const QString &walletName = "") {}

    const QString& getWalletPriority() const { return m_priorityWallet; }
    void cleareWalletPriority() { m_priorityWallet.clear(); }
    bool isFirstRespond() { return m_isFirstRespond; }

    virtual void startBackgroundUpdate(const QStringList& walletsList) { m_walletsForUpdate = walletsList; }
public slots:
    virtual void updateListWallets() {}

signals:
    void walletInfoChanged(const CommonWallet::WalletInfo& info, const QString& networkName = "");
    void listWalletChanged();
    void firstWalletListRespond();
protected:
    void sendWalletListChanged();
    void sendIsFirstUpdate();

    QStringList getActiveWalletList();
protected:
    QTimer* m_fullUpdate = nullptr;
    QMap<QString, CommonWallet::WalletInfo> m_walletsInfo;
    QStringList m_walletsForUpdate;
    QStringList m_walletsQueued;

    QVariantList m_duplicateWallets;
    QString m_priorityWallet = "";

    const int FULL_TIMEOUT_UPDATE = 60000;

    bool m_isFirstRespond = false;
};

