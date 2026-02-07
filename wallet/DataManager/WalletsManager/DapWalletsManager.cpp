#include "DapWalletsManager.h"
#include "DapDataManager.h"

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
    connect(m_walletsNode, &DapWalletsManagerBase::walletStatusChanged, this, [this] (const QString& walletName)
            {
                if(m_walletsInfo.contains(walletName) && m_walletsNode && m_walletsInfo.value(walletName).isNodeWallet)
                {
                    m_walletsInfo[walletName].status = m_walletsNode->getWalletsInfo().value(walletName).status;
                    emit walletStatusChanged(walletName);
                }
            });
    connect(m_walletsNode, &DapWalletsManagerBase::listWalletChanged, this, [this]
    {
        walletListChangedSlot();
    });
    connect(m_walletsNode, &DapWalletsManagerBase::walletInfoChanged, this, &DapWalletsManager::walletInfoChangedSlot);
    connect(m_walletsNode, &DapWalletsManagerBase::allWalletsInfoUpdated, this, &DapWalletsManager::onSubManagerAllWalletsInfoUpdated);
    connect(m_walletsNode, &DapWalletsManagerBase::walletInfoUpdated, this, [this] (const QString& walletName)
            {
                if(m_walletsInfo.contains(walletName) && m_walletsNode && m_walletsInfo.value(walletName).isNodeWallet)
                {
                    emit walletInfoUpdated(walletName);
                }
            });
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
    connect(m_walletsApp, &DapWalletsManagerBase::walletStatusChanged, this, [this] (const QString& walletName)
            {
                if(m_walletsInfo.contains(walletName) && m_walletsApp && !m_walletsInfo.value(walletName).isNodeWallet)
                {
                    m_walletsInfo[walletName].status = m_walletsApp->getWalletsInfo().value(walletName).status;
                    emit walletStatusChanged(walletName);
                }
            });
    connect(m_walletsApp, &DapWalletsManagerBase::listWalletChanged, this, [this]
    {
        walletListChangedSlot();
    });
    connect(m_walletsApp, &DapWalletsManagerBase::walletInfoChanged, this, &DapWalletsManager::walletInfoChangedSlot);
    connect(m_walletsApp, &DapWalletsManagerBase::allWalletsInfoUpdated, this, &DapWalletsManager::onSubManagerAllWalletsInfoUpdated);
    connect(m_walletsApp, &DapWalletsManagerBase::walletInfoUpdated, this, [this] (const QString& walletName)
            {
                if(m_walletsInfo.contains(walletName) && m_walletsApp && !m_walletsInfo.value(walletName).isNodeWallet)
                {
                    emit walletInfoUpdated(walletName);
                }
            });
}

void DapWalletsManager::removeAppManager()
{
    if(m_walletsApp)
    {
        delete m_walletsApp;
        m_walletsApp = nullptr;
    }
}

QString DapWalletsManager::getWalletNameByAddr(const QString &addr)
{
    for(const auto& wallet: m_walletsInfo.keys())
    {
        for(const auto& netInfo: m_walletsInfo[wallet].walletInfo)
        {
            if(netInfo.address == addr)
            {
                return wallet;
            }
        }
    }
    return QString();
}

void DapWalletsManager::setCurrentWallet(const QPair<int, QString> &wallet)
{
    QString currentWalletName = m_currentWallet.second;
    QString newWalletName = wallet.second;

    if(currentWalletName == newWalletName)
    {
        if(wallet.first != m_currentWallet.first)
        {
            // Update only index, keep the same wallet name
            m_currentWallet.first = wallet.first;
            emit currentWalletChanged();
        }
        return;
    }
    
    // Wallet name changed
    m_currentWallet = wallet;
    updateWalletInfo();
    emit currentWalletChanged();
    
    // Emit signals for configuration save and model updates
    if(!newWalletName.isEmpty())
    {
        emit walletConfigSaveRequired(newWalletName);
        emit walletModelUpdateRequired(newWalletName, m_currentNetwork);
    }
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

void DapWalletsManager::setCurrentWallet(int index)
{
    QPair<int,QString> newWallet;
    auto& walletsInfo = getWalletsInfo();
    if(index == -1 || walletsInfo.isEmpty())
    {
        newWallet = {-1, ""};
    }
    else if(walletsInfo.size() > index)
    {
        QStringList list = walletsInfo.keys();
        newWallet = {index, list[index]};
    }
    else
    {
        newWallet = {0, walletsInfo.first().walletName};
    }
    setCurrentWallet(std::move(newWallet));
}

void DapWalletsManager::setCurrentWallet(const QString& walletName)
{
    QPair<int,QString> newWallet;
    auto& walletsInfo = getWalletsInfo();
    if(walletsInfo.isEmpty())
    {
        newWallet = {-1, ""};
    }
    else if(walletName.isEmpty() || walletName.trimmed().isEmpty())
    {
        newWallet = {0, walletsInfo.first().walletName};
    }
    else if(walletsInfo.contains(walletName))
    {
        int index = getIndexWallet(walletName);
        newWallet = {index, walletName};
    }
    else
    {
        newWallet = {0, walletsInfo.first().walletName};
    }
    setCurrentWallet(std::move(newWallet));
}

void DapWalletsManager::removeWallet(const QString &walletName)
{
    if(m_walletsInfo.contains(walletName))
    {
        m_walletsInfo.remove(walletName);
    }
}

void DapWalletsManager::updateWalletInfo(const QString& walletName)
{
    QString updateWalletName = walletName.isEmpty() ? m_currentWallet.second : walletName;
    if(!m_walletsInfo.contains(updateWalletName))
    {
        return;
    }
    if(m_walletsNode && m_isBackGroundUpdate) m_walletsNode->setBackgroundUpdateKey();
    if(m_walletsApp && m_isBackGroundUpdate) m_walletsApp->setBackgroundUpdateKey();

    if(m_walletsInfo.value(updateWalletName).isNodeWallet)
    {
        if(m_walletsNode) m_walletsNode->updateInfoWallets(updateWalletName);
        if(m_walletsApp) m_walletsApp->cleareWalletPriority();
    }
    else
    {
        if(m_walletsApp) m_walletsApp->updateInfoWallets(updateWalletName);
        if(m_walletsNode) m_walletsNode->cleareWalletPriority();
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
    m_walletsInfo.clear();
    emit walletListChanged();
}

void DapWalletsManager::cleareAndUpdate()
{
    m_walletsInfo.clear();
    cleareData();
    updateData();
}

void DapWalletsManager::startPolling()
{
    qInfo() << "[DapWalletsManager] Starting wallet polling";
    if(m_walletsApp)
    {
        m_walletsApp->startPolling();
    }
    // Note: m_walletsNode uses initManager() triggered by networkListChanged signal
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

void DapWalletsManager::updateAllWallets()
{
    if(m_walletsNode) m_walletsNode->startBackgroundUpdate();
    if(m_walletsApp) m_walletsApp->startBackgroundUpdate();
    m_isBackGroundUpdate = true;
}

void DapWalletsManager::stopAllWalletsUpdate()
{
    if(m_walletsNode) m_walletsNode->stopBackgroundUpdate();
    if(m_walletsApp) m_walletsApp->stopBackgroundUpdate();
    m_isBackGroundUpdate = false;
}

void DapWalletsManager::updateAllWalletsInfo()
{
    if(m_walletsNode) m_walletsNode->updateAllWalletsInfo();
    if(m_walletsApp) m_walletsApp->updateAllWalletsInfo();
}

bool DapWalletsManager::isUpdatingAllWallets() const
{
    // Check if any sub-manager update is still pending
    bool nodeUpdating = m_walletsNode && m_walletsNode->isUpdatePending();
    bool appUpdating = m_walletsApp && m_walletsApp->isUpdatePending();
    return nodeUpdating || appUpdating;
}

int DapWalletsManager::getIndexWallet(const QString &walletName) const
{
    auto& walletsInfo = getWalletsInfo();
    QStringList walletsList = walletsInfo.keys();
    int index = -1;
    for(int i = 0; i < walletsList.size(); i++)
    {
        if(walletName == walletsList[i])
        {
            index = i;
            break;
        }
    }
    return index;
}

void DapWalletsManager::firstWalletListRespondSlot()
{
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
                walletList.remove(wallet.walletName);
                walletList.insert(wallet.walletName, wallet);
            }
        }
        {
            QMutexLocker locker(&m_walletsInfoMutex);
            m_walletsInfo = std::move(walletList);
        }

        propagateAuthorizedWalletLists();
        emit walletListChanged();

        QString walletName = getCurrentWallet().second;
        QString managersWallet = getCurrentWalletManagers();
        if(!walletName.isEmpty() && !m_walletsInfo.isEmpty()
            && m_walletsInfo.contains(walletName)
            && (managersWallet.isEmpty() || managersWallet != walletName ))
        {
            setCurrentWallet({0, m_walletsInfo.firstKey()});
        }
        else
        {
            updateWalletInfo();
        }
    }
}

void DapWalletsManager::propagateAuthorizedWalletLists()
{
    QStringList nodeWallets;
    QStringList appWallets;

    for(const auto &walletName : m_walletsInfo.keys())
    {
        const auto &info = m_walletsInfo.value(walletName);
        if(info.isNodeWallet)
        {
            nodeWallets.append(walletName);
        }
        else
        {
            appWallets.append(walletName);
        }
    }

    if(m_walletsNode)
    {
        m_walletsNode->setAuthtorizedList(nodeWallets);
    }
    if(m_walletsApp)
    {
        m_walletsApp->setAuthtorizedList(appWallets);
    }
}

void DapWalletsManager::walletInfoChangedSlot(const CommonWallet::WalletInfo& info, const QString& networkName)
{
    QString walletName = info.walletName;
    if(walletName.isEmpty())
    {
        return;
    }

    QMutexLocker locker(&m_walletsInfoMutex);
    if(!m_walletsInfo.contains(walletName))
    {
        locker.unlock();
        walletListChangedSlot();
        WARNING << QString("The list does not contain the %1 wallet.").arg(walletName);
        return;
    }
    if(m_walletsInfo.value(walletName).isNodeWallet != info.isNodeWallet)
    {
        return;
    }
    
    CommonWallet::WalletInfo oldWalletInfo = m_walletsInfo.value(walletName);
    QStringList networkList = m_dataManager->getNetworkList();
    auto hasAllAddresses = [&networkList](const CommonWallet::WalletInfo& walletInfo) -> bool
    {
        return std::all_of(networkList.begin(), networkList.end(), 
            [&walletInfo](const QString& network)
            {
                return walletInfo.walletInfo.contains(network) && 
                       !walletInfo.walletInfo[network].address.isEmpty();
            });
    };

    bool oldWalletHadAllAddresses = hasAllAddresses(oldWalletInfo);
    bool newWalletHasAllAddresses = hasAllAddresses(info);
    
    m_walletsInfo.insert(walletName, info);
    locker.unlock();

    emit walletInfoChanged(walletName, networkName);

    if(newWalletHasAllAddresses && !oldWalletHadAllAddresses)
    {
        emit walletAllAddressesAssigned(walletName);
        qDebug() << QString("[DapWalletsManager] All addresses assigned for wallet: %1").arg(walletName);
    }
}

bool DapWalletsManager::isBaseDataRespond()
{
    bool nodeResult = false;
    bool appResult = false;
    if(m_walletsNode)
    {
        nodeResult = m_walletsNode->isFirstRespond();
    }
    else
    {
        nodeResult = true;
    }
    if(m_walletsApp)
    {
        appResult = m_walletsApp->isFirstRespond();

    }
    else
    {
        appResult = true;
    }
    return nodeResult && appResult;
}

const QString DapWalletsManager::getCurrentWalletManagers()
{
    QString appWallet, nodeWallet;
    if(m_walletsNode)
    {
        nodeWallet = m_walletsNode->getWalletPriority();
    }
    if(m_walletsApp)
    {
        appWallet = m_walletsApp->getWalletPriority();
    }

    if(!nodeWallet.isEmpty())
    {
        return nodeWallet;
    }
    else if(!appWallet.isEmpty())
    {
        return appWallet;
    }
    return QString();
}

void DapWalletsManager::onSubManagerAllWalletsInfoUpdated()
{
    // Emit signal only when all sub-managers have finished updating
    if(!isUpdatingAllWallets())
    {
        emit allWalletsInfoUpdated();
    }
}

QMap<QString, CommonWallet::WalletInfo> DapWalletsManager::getWalletsInfoCopy() const
{
    QMutexLocker locker(&m_walletsInfoMutex);
    return m_walletsInfo;
}

void DapWalletsManager::updateWalletNetworkInfo(const QString& walletName, const QString& network,
                                                 const CommonWallet::WalletNetworkInfo& netInfo)
{
    QMutexLocker locker(&m_walletsInfoMutex);
    if(!m_walletsInfo.contains(walletName))
    {
        qWarning() << "[DapWalletsManager] updateWalletNetworkInfo: wallet not found:" << walletName;
        return;
    }
    m_walletsInfo[walletName].walletInfo.insert(network, netInfo);
    locker.unlock();

    emit walletInfoChanged(walletName, network);
}
