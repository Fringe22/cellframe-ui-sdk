#pragma once

#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include "CommandKeys.h"
#include "DapCommonMethods.h"
#include "DataManager/DapAbstractDataManager.h"
#include "DataManager/WalletInfo.h"
class DapWalletsManagerBase : public DapAbstractDataManager
{
    Q_OBJECT
public:
    DapWalletsManagerBase(DapServiceControllerBase *serviceController);
     
    void setCurrentNetwork(const QString& network);

    virtual void startRequest() {};
    const QMap<QString, CommonWallet::WalletInfo>& getWalletsInfo() const {return m_walletsInfo; }
    const QVariantList& getDuplicateWallets() const {return m_duplicateWallets; }

    virtual void updateInfoWallets(const QString &walletName = "") {}
public slots:
    virtual void updateListWallets() {}
signals:
    void walletListChanged();
    // void walletInfoChanged(const QString& walletName, const QString& networkName = "");
    void walletInfoChanged(const CommonWallet::WalletInfo& info, const QString& networkName = "");
    void firstWalletListRespond();
protected:
    void sendWalletListChanged();
protected:
    QMap<QString, CommonWallet::WalletInfo> m_walletsInfo;

    QVariantList m_duplicateWallets;

    bool m_isFirstRespond = false;
};

