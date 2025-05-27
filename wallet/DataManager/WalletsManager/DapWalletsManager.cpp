#include "DapWalletsManager.h"
#include "DataManager/DapDataManager.h"

#define DEBUG qDebug() << "[DapWalletsManager] "
#define WARNING qWarning() << "[DapWalletsManager] "

DapWalletsManager::DapWalletsManager(DapDataManager *dataManager)
: DapAbstractDataManager(dataManager)
{
    connect(m_dataManager, &DapDataManager::networkListChanged, this, &DapWalletsManager::walletListChangedSlot);
}

DapWalletsManager::~DapWalletsManager()
{
    removeNodeManager();
    removeAppManager();
}

void DapWalletsManager::createNodeManager()
{
    if(!m_walletsNode) m_walletsNode = new DapWalletsManagerNode(m_dataManager);

    connect(m_walletsNode, &DapWalletsManagerBase::firstWalletListRespond, this, &DapWalletsManager::firstWalletListRespondSlot);
    connect(m_walletsNode, &DapWalletsManagerBase::listWalletChanged, this, [this]
    {
        walletListChangedSlot();
    });
    connect(m_walletsNode, &DapWalletsManagerBase::walletInfoChanged, this, &DapWalletsManager::walletInfoChangedSlot);
}

void DapWalletsManager::removeNodeManager()
{
    if(m_walletsNode)
    {
        delete m_walletsNode;
        m_walletsNode = nullptr;
    }
}

void DapWalletsManager::createAppManager(const QString& priorityPath, const QString &migratePath, const QStringList& otherPath)
{
    if(!m_walletsApp) m_walletsApp = new DapWalletsManagerApp(m_dataManager, priorityPath, migratePath, otherPath);

    connect(m_walletsApp, &DapWalletsManagerBase::firstWalletListRespond, this, &DapWalletsManager::firstWalletListRespondSlot);
    connect(m_walletsApp, &DapWalletsManagerBase::listWalletChanged, this, [this]
    {
        walletListChangedSlot();
    });
    connect(m_walletsApp, &DapWalletsManagerBase::walletInfoChanged, this, &DapWalletsManager::walletInfoChangedSlot);
}

void DapWalletsManager::removeAppManager()
{
    if(m_walletsApp)
    {
        delete m_walletsApp;
        m_walletsApp = nullptr;
    }
}

void DapWalletsManager::setCurrentWallet(const QPair<int, QString> &wallet)
{
    if(m_currentWallet == wallet)
    {
        return;
    }
    m_currentWallet = wallet;
    updateWalletInfo();
    emit currentWalletChanged();
}

void DapWalletsManager::setCurrentNetwork(const QString &network)
{
    if(m_currentNetwork == network)
    {
        return;
    }
    m_currentNetwork = network;
    emit currentNetworkChanged();
}

void DapWalletsManager::removeWallet(const QString &walletName)
{
    if(m_walletsInfo.contains(walletName))
    {
        m_walletsInfo.remove(walletName);
    }
}

void DapWalletsManager::updateWalletInfo()
{
    QString currentWalletName = m_currentWallet.second;
    if(!m_walletsInfo.contains(currentWalletName))
    {
        return;
    }
    if(m_walletsInfo.value(currentWalletName).isNodeWallet)
    {
        if(m_walletsNode) m_walletsNode->updateInfoWallets(currentWalletName);
    }
    else
    {
        if(m_walletsApp) m_walletsApp->updateInfoWallets(currentWalletName);
    }
}

void DapWalletsManager::updateListWallets()
{
    if(m_walletsNode) m_walletsNode->updateListWallets();
    if(m_walletsApp) m_walletsApp->updateListWallets();
}

void DapWalletsManager::updateData()
{
    if(m_walletsNode) m_walletsNode->updateData();
    if(m_walletsApp) m_walletsApp->updateData();
}

void DapWalletsManager::cleareData()
{
    if(m_walletsNode) m_walletsNode->cleareData();
    if(m_walletsApp) m_walletsApp->cleareData();
}

void DapWalletsManager::cleareAndUpdate()
{
    m_walletsInfo.clear();
    m_firstRespondCounter = 0;
    cleareData();
    updateData();
}

void DapWalletsManager::setWalletPaths(const QString &priorityPath, const QString &migratePath, const QStringList &otherPath)
{
    if(m_walletsApp) m_walletsApp->setWalletPaths(priorityPath, migratePath, otherPath);
}

bool DapWalletsManager::walletIsLoad(const QString& walletName) const
{
    if(!m_walletsInfo.contains(walletName))
    {
        return false;
    }
    const auto& netList = m_walletsInfo[walletName].walletInfo;
    if(netList.isEmpty())
    {
        return false;
    }
    int size = netList.size();
    int count = 0;
    for(const auto& netInfo: netList)
    {
        if(netInfo.isLoad) count++;
    }
    return count == size;
}

void DapWalletsManager::firstWalletListRespondSlot()
{
    if(!isBaseDataRespond())
    {
        m_firstRespondCounter++;
    }

    if(isBaseDataRespond())
    {
        walletListChangedSlot();
    }
}

void DapWalletsManager::walletListChangedSlot()
{
    QVariantList duplicateWallets;
    if(isBaseDataRespond())
    {
        QMap<QString, CommonWallet::WalletInfo> walletList;
        if(m_walletsApp)
        {
            walletList = m_walletsApp->getWalletsInfo();
        }
        if(m_walletsNode)
        {
            const auto&  walletListNode = m_walletsNode->getWalletsInfo();
            for(const auto& wallet: walletListNode)
            {
                if(walletList.contains(wallet.walletName))
                {
                    QJsonObject doubleWallet;
                    doubleWallet.insert("walletName", wallet.walletName);
                    doubleWallet.insert("walletPath", wallet.path);
                    duplicateWallets.append(doubleWallet);
                }
                walletList.insert(wallet.walletName, wallet);
            }
        }
        m_walletsInfo = std::move(walletList);
        emit walletListChanged();
    }

    if(!getCurrentWallet().second.isEmpty() && !m_walletsInfo.contains(getCurrentWallet().second))
    {
        if(!m_walletsInfo.isEmpty())
        {
            setCurrentWallet({0, m_walletsInfo.firstKey()});
        }
    }
}

void DapWalletsManager::walletInfoChangedSlot(const CommonWallet::WalletInfo& info, const QString& networkName)
{
    QString walletName = info.walletName;
    if(walletName.isEmpty())
    {
        return;
    }
    if(!m_walletsInfo.contains(walletName))
    {
        WARNING << QString("The list does not contain the %1 wallet.").arg(walletName);
        return;
    }
    if(m_walletsInfo.value(walletName).isNodeWallet != info.isNodeWallet)
    {
        return;
    }
    m_walletsInfo.insert(walletName, info);
    emit walletInfoChanged(walletName, networkName);
}

bool DapWalletsManager::isBaseDataRespond()
{
    int count = 0;
    if(m_walletsNode) count++;
    if(m_walletsApp) count++;
    return m_firstRespondCounter == count;
}
