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
    connect(m_walletsApp, &DapWalletsManagerApp::walletRemoved, this, &DapWalletsManager::walletRemoved);
}

void DapWalletsManager::removeAppManager()
{
    if(m_walletsApp)
    {
        delete m_walletsApp;
        m_walletsApp = nullptr;
    }
}

void DapWalletsManager::initCache(const QString &dataPath)
{
    if (!m_cache)
    {
        m_cache = new DapWalletCache(dataPath, this);
    }

    // If cleareAndUpdate() already loaded cache, skip redundant re-read
    if (m_isCachedData && !m_walletsInfo.isEmpty())
    {
        DEBUG << "Cache already loaded by cleareAndUpdate(), skipping re-read";
        return;
    }

    if (m_cache->hasCachedData())
    {
        auto cachedWallets = m_cache->load();
        if (!cachedWallets.isEmpty())
        {
            m_walletsInfo = std::move(cachedWallets);
            m_isCachedData = true;
            DEBUG << "Loaded" << m_walletsInfo.size() << "wallets from cache";
            emit walletListChanged();
            emit cachedDataStateChanged(true);
        }
    }
}

void DapWalletsManager::fallbackToCache()
{
    if (m_isCachedData)
    {
        return; // Already in cached mode
    }

    // Current m_walletsInfo may still contain valid live data —
    // keep it as-is and just mark it as "cached" so UI knows we're offline.
    if (!m_walletsInfo.isEmpty())
    {
        m_isCachedData = true;
        DEBUG << "Falling back to cached mode with" << m_walletsInfo.size() << "wallets (from live data)";
        emit cachedDataStateChanged(true);
        emit walletListChanged();
        return;
    }

    // m_walletsInfo is empty — try to load from disk
    if (m_cache && m_cache->hasCachedData())
    {
        auto cachedWallets = m_cache->load();
        if (!cachedWallets.isEmpty())
        {
            m_walletsInfo = std::move(cachedWallets);
            m_isCachedData = true;
            DEBUG << "Loaded" << m_walletsInfo.size() << "wallets from disk cache (fallback)";
            emit walletListChanged();
            emit cachedDataStateChanged(true);
        }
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
    if (!newWalletName.isEmpty())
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

void DapWalletsManager::removeWalletFromDisk(const QVariantMap &walletList)
{
    if(m_walletsApp)
    {
        m_walletsApp->removeWallet(walletList);
    }
}

void DapWalletsManager::updateWalletInfo(const QString& walletName)
{
    QString updateWalletName = walletName.isEmpty() ? m_currentWallet.second : walletName;
    if(!m_walletsInfo.contains(updateWalletName))
    {
        return;
    }

    // In cached mode, don't request wallet info from sub-managers.
    // The cached data already has complete balances — sub-manager responses
    // would overwrite it with incomplete skeleton data.
    if (m_isCachedData)
    {
        DEBUG << "Skipping wallet info request in cached mode for" << updateWalletName;
        return;
    }

    if(m_walletsNode && m_isBackGroundUpdate) m_walletsNode->setBackgroundUpdateKey();
    if(m_walletsApp && m_isBackGroundUpdate) m_walletsApp->setBackgroundUpdateKey();

    if(m_walletsInfo.value(updateWalletName).isNodeWallet)
    {
        if(m_walletsNode) m_walletsNode->updateInfoWallets(updateWalletName);
        if(m_walletsApp && !m_walletsApp->isBusy()) m_walletsApp->cleareWalletPriority();
    }
    else
    {
        if(m_walletsApp) m_walletsApp->updateInfoWallets(updateWalletName);
        if(m_walletsNode && !m_walletsNode->isBusy()) m_walletsNode->cleareWalletPriority();
    }
}

void DapWalletsManager::updateListWallets()
{
    if(m_walletsNode) m_walletsNode->updateListWallets();
    if(m_walletsApp) m_walletsApp->updateListWallets();
}

void DapWalletsManager::setWalletStatus(const QString &walletName, const QString &status)
{
    if (!m_walletsInfo.contains(walletName))
        return;
    if (m_walletsInfo[walletName].status == status)
        return;
    m_walletsInfo[walletName].status = status;

    bool hasTokenData = false;
    for (auto it = m_walletsInfo[walletName].walletInfo.begin(); it != m_walletsInfo[walletName].walletInfo.end(); ++it)
    {
        if (!it.value().networkInfo.isEmpty()) { hasTokenData = true; break; }
    }

    if (m_isCachedData && !hasTokenData && m_cache)
    {
        auto diskCache = m_cache->load();
        if (diskCache.contains(walletName) && !diskCache[walletName].walletInfo.isEmpty())
        {
            m_walletsInfo[walletName].walletInfo = diskCache[walletName].walletInfo;
        }
    }

    if (!m_walletsInfo[walletName].walletInfo.isEmpty())
    {
        m_walletsInfo[walletName].isLoad = true;
    }

    emit walletStatusChanged(walletName);
    emit walletListChanged();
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
    // Do NOT delete cache file — only clear runtime data
    emit walletListChanged();
}

void DapWalletsManager::cleareAndUpdate()
{
    m_isCachedData = false;

    // Clear sub-managers and runtime data WITHOUT emitting walletListChanged —
    // we may immediately restore from cache, so avoid a redundant empty-list signal.
    if(m_walletsNode) m_walletsNode->cleareData();
    if(m_walletsApp) m_walletsApp->cleareData();
    m_walletsInfo.clear();

    // Try to restore from cache before live data arrives
    if (m_cache && m_cache->hasCachedData())
    {
        auto cachedWallets = m_cache->load();
        if (!cachedWallets.isEmpty())
        {
            m_walletsInfo = std::move(cachedWallets);
            m_isCachedData = true;
            emit cachedDataStateChanged(true);
        }
    }

    // Emit once — either cached data or empty list
    emit walletListChanged();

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

void DapWalletsManager::updateAllWallets()
{
    if(m_walletsNode) m_walletsNode->startBackgroundUpdate();
    if(m_walletsApp) m_walletsApp->startBackgroundUpdate();
    m_isBackGroundUpdate = true;
}

void DapWalletsManager::updateAllWalletsInfo()
{
    if(m_walletsNode) m_walletsNode->updateAllWalletsInfo();
    if(m_walletsApp) m_walletsApp->updateAllWalletsInfo();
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
        // While in cache mode, don't overwrite rich cached data (balances, addresses)
        // with skeleton data from file scan when no networks are available.
        // When networks arrive, this slot fires again via networkListChanged signal.
        if (m_isCachedData && m_dataManager->getNetworkList().isEmpty())
        {
            DEBUG << "Skipping wallet list update — cached mode, no networks yet";
            return;
        }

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
                // Preserve path from app manager — node wallets in LOCAL mode
                // don't carry a path, but the .dwallet file path is known
                // to the app manager and is needed for caching.
                QString appPath;
                if(walletList.contains(wallet.walletName))
                {
                    appPath = walletList.value(wallet.walletName).path;
                    QJsonObject doubleWallet;
                    doubleWallet.insert("walletName", wallet.walletName);
                    doubleWallet.insert("walletPath", wallet.path);
                    duplicateWallets.append(doubleWallet);
                }
                walletList.remove(wallet.walletName);
                walletList.insert(wallet.walletName, wallet);
                if (wallet.path.isEmpty() && !appPath.isEmpty())
                {
                    walletList[wallet.walletName].path = appPath;
                }
            }
        }

        // Only replace cached data when we actually have live data from at least one manager
        bool hasLiveData = (m_walletsApp && m_walletsApp->isFirstRespond())
                        || (m_walletsNode && m_walletsNode->isFirstRespond());

        if (hasLiveData || !m_isCachedData)
        {
            // Preserve rich cached data when transitioning to live mode before full info arrives from node.
            // Node managers often return skeleton data (name/path only) without addresses/balances/pkey.
            for (auto it = walletList.begin(); it != walletList.end(); ++it)
            {
                if (m_walletsInfo.contains(it.key()))
                {
                    const auto &existing = m_walletsInfo.value(it.key());
                    // Preserve walletInfo (network data with addresses/balances)
                    if (it->walletInfo.isEmpty() && !existing.walletInfo.isEmpty())
                    {
                        it->walletInfo = existing.walletInfo;
                    }
                    else if (!it->walletInfo.isEmpty() && !existing.walletInfo.isEmpty())
                    {
                        for (auto nit = it->walletInfo.begin(); nit != it->walletInfo.end(); ++nit)
                        {
                            if (nit->networkInfo.isEmpty() && existing.walletInfo.contains(nit.key())
                                && !existing.walletInfo[nit.key()].networkInfo.isEmpty())
                            {
                                nit->networkInfo = existing.walletInfo[nit.key()].networkInfo;
                            }
                        }
                    }
                    // Preserve publicKeyHash if new data doesn't have it
                    if (it->publicKeyHash.isEmpty() && !existing.publicKeyHash.isEmpty())
                    {
                        it->publicKeyHash = existing.publicKeyHash;
                    }
                    // Preserve walletSign if new data doesn't have it
                    if (it->walletSign.isEmpty() && !existing.walletSign.isEmpty())
                    {
                        it->walletSign = existing.walletSign;
                    }
                    // Preserve path if new data doesn't have it (node wallets lack path)
                    if (it->path.isEmpty() && !existing.path.isEmpty())
                    {
                        it->path = existing.path;
                    }
                    // Preserve isLoad from cached data
                    if (!it->isLoad && existing.isLoad)
                    {
                        it->isLoad = existing.isLoad;
                    }
                }
            }
            m_walletsInfo = std::move(walletList);
        }

        // Transition from cache to live data
        if (m_isCachedData && hasLiveData)
        {
            m_isCachedData = false;
            emit cachedDataStateChanged(false);
            DEBUG << "Transitioned from cached to live wallet data — signal emitted";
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
    if(!m_walletsInfo.contains(walletName))
    {
        walletListChangedSlot();
        WARNING << QString("The list does not contain the %1 wallet.").arg(walletName);
        return;
    }
    if(m_walletsInfo.value(walletName).isNodeWallet != info.isNodeWallet)
    {
        return;
    }

    // In cached mode, don't overwrite cached data with sub-manager responses.
    // These may be stale/incomplete responses from requests sent before Reset.
    if (m_isCachedData)
    {
        DEBUG << "Ignoring wallet info update in cached mode for" << walletName;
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

    // Preserve local path — node wallets in LOCAL mode don't carry a path,
    // but the app manager (or cache) may have set it earlier.
    QString preservedPath = oldWalletInfo.path;

    m_walletsInfo.insert(walletName, info);

    if (m_walletsInfo[walletName].path.isEmpty() && !preservedPath.isEmpty())
    {
        m_walletsInfo[walletName].path = preservedPath;
    }

    emit walletInfoChanged(walletName, networkName);

    // Incrementally merge valid data into cache
    if (m_cache && !m_isCachedData)
    {
        m_cache->merge(m_walletsInfo);
    }

    if (newWalletHasAllAddresses && !oldWalletHadAllAddresses)
    {
        emit walletAllAddressesAssigned(walletName);
        qDebug() << QString("[DapWalletsManager] All addresses assigned for wallet: %1").arg(walletName);
    }
}

bool DapWalletsManager::isBaseDataRespond()
{
    // If we have cached data and wallets info is not empty, allow UI to render
    if (m_isCachedData && !m_walletsInfo.isEmpty())
    {
        return true;
    }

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
    bool nodeFinished = !m_walletsNode || m_walletsNode->getUpdateType() != DapWalletsManagerBase::UpdateType::SINGLE_INFO_UPDATE;
    bool appFinished = !m_walletsApp || m_walletsApp->getUpdateType() != DapWalletsManagerBase::UpdateType::SINGLE_INFO_UPDATE;

    if (nodeFinished && appFinished)
    {
        emit allWalletsInfoUpdated();
    }
}
