#include "DapDataManager.h"

#include "NetworkManager/DapNetworksManagerLocal.h"
#include "NetworkManager/DapNetworksManagerRemote.h"
#include "WalletsManager/DapWalletsManager.h"
#include "FeeManager/DapFeeManager.h"

DapDataManager::DapDataManager()
    : QObject()
{
    qRegisterMetaType<NetworkInfo>();
}

void DapDataManager::setNodeConfig(const NodeConfig& config)
{
    if (m_nodeConfig != config) {
        qInfo() << "[DapDataManager] NodeConfig changed:"
                << "mode:" << config.nodeMode
                << "url:" << config.nodeUrl;
        m_nodeConfig = config;
        emit nodeConfigChanged(config);
    }
}

void DapDataManager::startPolling()
{
    qInfo() << "[DapDataManager] Starting all managers polling";
    
    // Start network polling (for remote/light mode)
    if (auto* remoteManager = qobject_cast<DapNetworksManagerRemote*>(m_networksManager)) {
        remoteManager->startPolling();
    }
    
    // Start wallet polling
    if (m_walletsManager) {
        m_walletsManager->startPolling();
    }
    
    // FeeManager uses initManager() triggered by networkListChanged signal
}

void DapDataManager::updateManagersByUrl()
{
    m_networksManager->netListClearAndUpdate();
}

void DapDataManager::configureManagers(const QString& nodeMode
                                       , const QString& priorityWalletPath, const QString &migrateWalletPath, const QStringList& otherWalletPath)
{
    qInfo() << "[DapDataManager] configureManagers called with nodeMode:" << nodeMode;
    
    if(m_networksManager)
    {
        m_networksManager->disconnect();
        m_networksManager->deleteLater();
        m_networksManager = nullptr;
    }

    if(nodeMode == Dap::NodeMode::LOCAL_MODE)
    {
        qInfo() << "[DapDataManager] Creating LOCAL network manager";
        m_networksManager = new DapNetworksManagerLocal(this);
    }
    else
    {
        qInfo() << "[DapDataManager] Creating REMOTE network manager";
        m_networksManager = new DapNetworksManagerRemote(this);
    }

    if(!m_walletsManager)
    {
        m_walletsManager = new DapWalletsManager(this);
    }

    m_walletsManager->removeNodeManager();

    if(nodeMode == Dap::NodeMode::LIGHT_MODE)
    {
        qInfo() << "[DapDataManager] LIGHT mode - creating AppManager only";
        m_walletsManager->createAppManager(priorityWalletPath, migrateWalletPath, otherWalletPath);
    }
    else
    {
        qInfo() << "[DapDataManager] LOCAL/REMOTE mode - creating NodeManager AND AppManager";
        m_walletsManager->createNodeManager();
        m_walletsManager->createAppManager(priorityWalletPath, migrateWalletPath, otherWalletPath);
    }

    // NOTE: Don't call cleareAndUpdate() here - polling should start explicitly via startPolling()
    // after system is fully initialized and nodeUrl is available.
    // m_walletsManager->cleareAndUpdate();
    m_walletsManager->cleareData(); // Only clear data, don't start commands yet

    if(!m_feeManager)
    {
        m_feeManager = new DapFeeManager(this);
    }
    else
    {
        m_feeManager->clearAndUpdateFee();
    }

    connect(m_networksManager, &DapNetworksManagerBase::networkListChanged, this, &DapDataManager::networkListChanged);
    connect(m_networksManager, &DapNetworksManagerBase::sigUpdateItemNetLoad, this, &DapDataManager::sigUpdateItemNetLoad);
    connect(m_networksManager, &DapNetworksManagerBase::updateNetworkInfoSignal, this, &DapDataManager::updateNetworkInfoSignal);
    connect(m_networksManager, &DapNetworksManagerBase::deleteNetworksSignal, this, &DapDataManager::deleteNetworksSignal);
    connect(m_networksManager, &DapNetworksManagerBase::isConnectedChanged, this, &DapDataManager::isConnectedChanged);

}

const QStringList& DapDataManager::getNetworkList() const
{
    Q_ASSERT_X(m_networksManager, "DapDataManager", "NetworkManager not found");
    return m_networksManager->getNetworkList();
}

const CommonWallet::FeeInfo& DapDataManager::getFee(const QString& network)
{
    Q_ASSERT_X(m_feeManager, "DapDataManager", "FeeManager not found");
    return m_feeManager->getFee(network);
}

bool DapDataManager::isFeeEmpty()
{
    Q_ASSERT_X(m_feeManager, "DapDataManager", "FeeManager not found");
    return m_feeManager->isFeeEmpty();
}

bool DapDataManager::isFeeNetEmpty(const QString &net)
{
    Q_ASSERT_X(m_feeManager, "DapDataManager", "FeeManager not found");
    return m_feeManager->isFeeNetEmpty(net);
}

const QPair<int,QString>& DapDataManager::getCurrentWallet() const
{
    Q_ASSERT_X(m_walletsManager, "DapDataManager", "WalletManager not found");
    return m_walletsManager->getCurrentWallet();
}

const QString &DapDataManager::getCurrentNetwork() const
{
    Q_ASSERT_X(m_walletsManager, "DapDataManager", "WalletManager not found");
    return m_walletsManager->getCurrentNetwork();
}

QString DapDataManager::getDataPath()
{
    if (m_dataPathCallback) {
        return m_dataPathCallback();
    }
    return QString();
}

void DapDataManager::updateData()
{
    if(m_networksManager)   m_networksManager->updateData();
    if(m_walletsManager)    m_walletsManager->updateData();
    if(m_feeManager)        m_feeManager->updateData();
}

void DapDataManager::cleareData()
{
    if(m_networksManager)   m_networksManager->cleareData();
    if(m_walletsManager)    m_walletsManager->cleareData();
    if(m_feeManager)        m_feeManager->cleareData();
}

void DapDataManager::setWalletPaths(const QString &priorityPath, const QString &migratePath, const QStringList &otherPath)
{
    if(m_walletsManager)    m_walletsManager->setWalletPaths(priorityPath, migratePath, otherPath);
}
