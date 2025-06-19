#include "DapHistoryManager.h"
#include "DapDataManager.h"
#include "DapServiceControllerBase.h"
#include "CommandKeys.h"
#include "Factory/DapTaskRunner.h"
#include "DapCommonMethods.h"
// #include "DapNodeMode.h"
#include "DapCoin.h"
#include <QDebug>
#include <QDateTime>
#include <QMutexLocker>
#include <algorithm>

DapHistoryManager::DapHistoryManager(DapDataManager *dataManager)
    : DapAbstractDataManager(dataManager)
    , m_autoRefreshTimer(new QTimer(this))
    , m_requestQueueTimer(new QTimer(this))
{
    // Setup timers
    m_autoRefreshTimer->setSingleShot(false);
    m_autoRefreshTimer->setInterval(m_autoRefreshInterval * 1000);
    connect(m_autoRefreshTimer, &QTimer::timeout, this, &DapHistoryManager::autoRefreshTimeout);
    
    m_requestQueueTimer->setSingleShot(false);
    m_requestQueueTimer->setInterval(m_requestQueueProcessInterval);
    connect(m_requestQueueTimer, &QTimer::timeout, this, &DapHistoryManager::processQueuedRequests);
    
    qDebug() << "[DapHistoryManager] Initialized";
}

DapHistoryManager::~DapHistoryManager()
{
    m_autoRefreshTimer->stop();
    m_requestQueueTimer->stop();
    qDebug() << "[DapHistoryManager] Destroyed";
}

void DapHistoryManager::initManager()
{
    qDebug() << "[DapHistoryManager] Starting timers";
    m_autoRefreshTimer->start();
    m_requestQueueTimer->start();
}

void DapHistoryManager::updateData()
{
    qDebug() << "[DapHistoryManager] updateData called";
    // Refresh history for all active wallets
    for (auto it = m_walletsHistory.begin(); it != m_walletsHistory.end(); ++it) {
        if (it->isActive) {
            refreshHistory(it.key());
        }
    }
}

void DapHistoryManager::cleareData()
{
    qDebug() << "[DapHistoryManager] cleareData called";
    QMutexLocker locker(&m_requestMutex);
    
    m_walletsHistory.clear();
    m_requestQueue.clear();
    m_activeRequests.clear();
    m_historyStats.clear();
    
    m_autoRefreshTimer->stop();
    m_requestQueueTimer->stop();
}

void DapHistoryManager::loadHistoryChunk(const QString& walletName, 
                                         const QString& networkName, 
                                         int offset, 
                                         int limit)
{
    if (walletName.isEmpty() || networkName.isEmpty()) {
        qWarning() << "[DapHistoryManager] Invalid parameters for loadHistoryChunk";
        return;
    }
    
    if (limit <= 0) {
        limit = m_defaultChunkSize;
    }
    
    QString walletAddress = getWalletAddress(walletName, networkName);
    if (walletAddress.isEmpty()) {
        qWarning() << "[DapHistoryManager] No wallet address found for" << walletName << networkName;
        return;
    }
    
    // Check if request is already in progress
    QString requestKey = QString("%1:%2").arg(walletName, networkName);
    if (m_activeRequests.contains(requestKey)) {
        qDebug() << "[DapHistoryManager] Request already in progress for" << requestKey;
        return;
    }
    
    // Create and queue request
    HistoryRequest request;
    request.walletName = walletName;
    request.networkName = networkName;
    request.walletAddress = walletAddress;
    request.offset = offset;
    request.limit = limit;
    request.isIncremental = (offset > 0);
    request.requestTime = QDateTime::currentDateTime();
    
    queueHistoryRequest(request);
}

bool DapHistoryManager::hasMoreData(const QString& walletName, const QString& networkName) const
{
    auto walletIt = m_walletsHistory.find(walletName);
    if (walletIt == m_walletsHistory.end()) {
        return true;
    }
    
    auto networkIt = walletIt->networkData.find(networkName);
    if (networkIt == walletIt->networkData.end()) {
        return true;
    }
    
    return networkIt->hasMoreData;
}

int DapHistoryManager::getTotalLoadedCount(const QString& walletName, const QString& networkName) const
{
    auto walletIt = m_walletsHistory.find(walletName);
    if (walletIt == m_walletsHistory.end()) {
        return 0;
    }
    
    auto networkIt = walletIt->networkData.find(networkName);
    if (networkIt == walletIt->networkData.end()) {
        return 0;
    }
    
    return networkIt->totalLoadedCount;
}

bool DapHistoryManager::isLoading(const QString& walletName, const QString& networkName) const
{
    auto walletIt = m_walletsHistory.find(walletName);
    if (walletIt == m_walletsHistory.end()) {
        return false;
    }
    
    auto networkIt = walletIt->networkData.find(networkName);
    if (networkIt == walletIt->networkData.end()) {
        return false;
    }
    
    return networkIt->isLoading;
}

QVariantList DapHistoryManager::getHistoryForNetwork(const QString& walletName, 
                                                     const QString& networkName, 
                                                     int maxItems) const
{
    QVariantList result;
    
    auto walletIt = m_walletsHistory.find(walletName);
    if (walletIt == m_walletsHistory.end()) {
        return result;
    }
    
    auto networkIt = walletIt->networkData.find(networkName);
    if (networkIt == walletIt->networkData.end()) {
        return result;
    }
    
    const auto& items = networkIt->orderedItems;
    int itemsToReturn = (maxItems > 0) ? qMin(maxItems, items.size()) : items.size();
    
    result.reserve(itemsToReturn);
    for (int i = 0; i < itemsToReturn; ++i) {
        result.append(historyItemToVariant(items.at(i)));
    }
    
    return result;
}

QVariantList DapHistoryManager::getRecentHistory(const QString& walletName, int maxItems) const
{
    QVariantList result;
    QList<HistoryItem> allItems;
    
    auto walletIt = m_walletsHistory.find(walletName);
    if (walletIt == m_walletsHistory.end()) {
        return result;
    }
    
    // Collect all items from all networks
    for (const auto& networkData : walletIt->networkData) {
        allItems.append(networkData.orderedItems);
    }
    
    // Sort by timestamp (newest first)
    std::sort(allItems.begin(), allItems.end());
    
    int itemsToReturn = (maxItems > 0) ? qMin(maxItems, allItems.size()) : allItems.size();
    result.reserve(itemsToReturn);
    
    for (int i = 0; i < itemsToReturn; ++i) {
        result.append(historyItemToVariant(allItems.at(i)));
    }
    
    return result;
}

QVariantList DapHistoryManager::getAllHistory(const QString& walletName) const
{
    return getRecentHistory(walletName, -1);
}

void DapHistoryManager::refreshHistory(const QString& walletName, const QString& networkName)
{
    auto walletIt = m_walletsHistory.find(walletName);
    if (walletIt == m_walletsHistory.end()) {
        qDebug() << "[DapHistoryManager] Wallet not found for refresh:" << walletName;
        return;
    }
    
    if (networkName.isEmpty()) {
        // Refresh all networks for this wallet
        for (const QString& network : walletIt->networkData.keys()) {
            loadHistoryChunk(walletName, network, 0, m_defaultChunkSize);
        }
    } else {
        // Refresh specific network
        loadHistoryChunk(walletName, networkName, 0, m_defaultChunkSize);
    }
}

void DapHistoryManager::clearHistoryCache(const QString& walletName)
{
    if (walletName.isEmpty()) {
        m_walletsHistory.clear();
        m_historyStats.clear();
        qDebug() << "[DapHistoryManager] Cleared all history caches";
    } else {
        m_walletsHistory.remove(walletName);
        m_historyStats.remove(walletName);
        qDebug() << "[DapHistoryManager] Cleared history cache for" << walletName;
    }
}

QVariantMap DapHistoryManager::getHistoryStats(const QString& walletName) const
{
    QVariantMap result;
    
    auto statsIt = m_historyStats.find(walletName);
    if (statsIt == m_historyStats.end()) {
        return result;
    }
    
    const auto& stats = *statsIt;
    result["totalTransactions"] = stats.totalTransactions;
    result["totalNetworks"] = stats.totalNetworks;
    result["lastUpdateTime"] = stats.lastUpdateTime.toString(Qt::ISODate);
    result["activeNetworks"] = stats.activeNetworks;
    
    return result;
}

void DapHistoryManager::processHistoryResponse(const QVariant& rcvData)
{
    auto historyByte = rcvData.toByteArray();
    QJsonDocument doc = QJsonDocument::fromJson(historyByte);
    
    if (!doc.isObject()) {
        qWarning() << "[DapHistoryManager] Invalid JSON response";
        return;
    }
    
    QJsonObject jsonObj = doc.object();
    QString walletName = jsonObj["walletName"].toString();
    QString networkName = jsonObj["networkName"].toString();
    
    if (walletName.isEmpty() || networkName.isEmpty()) {
        qWarning() << "[DapHistoryManager] Missing wallet or network name in response";
        return;
    }
    
    // Remove from active requests
    QString requestKey = QString("%1:%2").arg(walletName, networkName);
    {
        QMutexLocker locker(&m_requestMutex);
        m_activeRequests.remove(requestKey);
    }
    
    auto& walletData = m_walletsHistory[walletName];
    auto& networkData = walletData.networkData[networkName];
    
    // Check if this response is a duplicate
    if (networkData.lastResponseCache == historyByte) {
        qDebug() << "[DapHistoryManager] Duplicate response ignored for" << requestKey;
        return;
    }
    
    emit historyLoadingStarted(walletName, networkName);
    networkData.isLoading = true;
    
    QJsonArray historyArray = jsonObj["history"].toArray();
    bool isIncrementalUpdate = jsonObj["isIncremental"].toBool(false);
    int offset = jsonObj["offset"].toInt(0);
    int totalCount = jsonObj["totalCount"].toInt(-1);
    
    // Parse new items
    QList<HistoryItem> newItems = parseHistoryFromJson(historyArray);
    
    // Update network data
    updateNetworkData(walletName, networkName, newItems, isIncrementalUpdate);
    
    // Cache response and update metadata
    networkData.lastResponseCache = historyByte;
    networkData.lastOffset = offset;
    networkData.lastUpdateTime = QDateTime::currentDateTime();
    networkData.isLoading = false;
    
    // Update hasMoreData flag
    if (totalCount >= 0) {
        networkData.hasMoreData = (networkData.totalLoadedCount < totalCount);
    } else {
        networkData.hasMoreData = (newItems.size() >= m_defaultChunkSize);
    }
    
    // Update statistics
    updateHistoryStats(walletName);
    
    // Emit signals
    emit historyDataLoaded(walletName, networkName, newItems.size());
    emit historyLoadingFinished(walletName, networkName, true);
    
    // Check for new transactions
    for (const auto& item : newItems) {
        emit newTransactionDetected(walletName, networkName, item.tx_hash);
    }
    
    qDebug() << "[DapHistoryManager] Processed" << newItems.size() 
             << "items for" << walletName << networkName;
}

void DapHistoryManager::autoRefreshTimeout()
{
    qDebug() << "[DapHistoryManager] Auto refresh triggered";
    
    for (auto it = m_walletsHistory.begin(); it != m_walletsHistory.end(); ++it) {
        if (it->isActive && !it->currentNetwork.isEmpty()) {
            loadHistoryChunk(it.key(), it->currentNetwork, 0, 10);
        }
    }
}

void DapHistoryManager::processQueuedRequests()
{
    QMutexLocker locker(&m_requestMutex);
    
    while (!m_requestQueue.isEmpty() && 
           m_activeRequests.size() < m_maxConcurrentRequests) {
        
        HistoryRequest request = m_requestQueue.dequeue();
        
        qint64 ageSeconds = request.requestTime.secsTo(QDateTime::currentDateTime());
        if (ageSeconds > 300) { // 5 minutes timeout
            qWarning() << "[DapHistoryManager] Dropping old request for" 
                       << request.walletName << request.networkName;
            continue;
        }
        
        executeHistoryRequest(request);
    }
}

QList<DapHistoryManager::HistoryItem> DapHistoryManager::parseHistoryFromJson(const QJsonArray& historyArray)
{
    QList<HistoryItem> items;
    items.reserve(historyArray.size());
    
    for (const auto& value : historyArray) {
        if (value.isObject()) {
            items.append(parseHistoryItemFromJson(value.toObject()));
        }
    }
    
    return items;
}

DapHistoryManager::HistoryItem DapHistoryManager::parseHistoryItemFromJson(const QJsonObject& itemObj)
{
    HistoryItem item;
    
    item.tx_hash = itemObj["tx_hash"].toString();
    item.wallet_name = itemObj["wallet_name"].toString();
    item.network = itemObj["network"].toString();
    item.token = itemObj["token"].toString();
    item.value = itemObj["value"].toString();
    item.direction = itemObj["direction"].toString();
    item.status = itemObj["status"].toString();
    item.address = itemObj["address"].toString();
    item.date = itemObj["date"].toString();
    item.date_to_secs = itemObj["date_to_secs"].toString().toLongLong();
    
    QDateTime dateTime = QDateTime::fromSecsSinceEpoch(item.date_to_secs);
    item.time = dateTime.toString("hh:mm:ss");
    
    return item;
}

QList<DapHistoryManager::HistoryItem> DapHistoryManager::findNewItems(
    const QSet<QString>& existingHashes,
    const QList<HistoryItem>& newData)
{
    QList<HistoryItem> newItems;
    newItems.reserve(newData.size());
    
    for (const auto& item : newData) {
        if (!existingHashes.contains(item.tx_hash)) {
            newItems.append(item);
        }
    }
    
    return newItems;
}

void DapHistoryManager::updateNetworkData(const QString& walletName,
                                          const QString& networkName,
                                          const QList<HistoryItem>& newItems,
                                          bool isIncrementalUpdate)
{
    auto& walletData = m_walletsHistory[walletName];
    auto& networkData = walletData.networkData[networkName];
    
    if (isIncrementalUpdate) {
        QList<HistoryItem> uniqueNewItems = findNewItems(networkData.existingHashes, newItems);
        
        for (const auto& item : uniqueNewItems) {
            networkData.itemsByHash[item.tx_hash] = item;
            networkData.existingHashes.insert(item.tx_hash);
        }
        
        networkData.orderedItems.append(uniqueNewItems);
        std::sort(networkData.orderedItems.begin(), networkData.orderedItems.end());
        
        networkData.totalLoadedCount += uniqueNewItems.size();
        
        trimCacheIfNeeded(networkData);
    } else {
        networkData.itemsByHash.clear();
        networkData.existingHashes.clear();
        networkData.orderedItems.clear();
        
        for (const auto& item : newItems) {
            networkData.itemsByHash[item.tx_hash] = item;
            networkData.existingHashes.insert(item.tx_hash);
            networkData.orderedItems.append(item);
        }
        
        std::sort(networkData.orderedItems.begin(), networkData.orderedItems.end());
        networkData.totalLoadedCount = newItems.size();
    }
}

void DapHistoryManager::trimCacheIfNeeded(NetworkHistoryData& networkData)
{
    if (networkData.orderedItems.size() <= m_maxCachedItems) {
        return;
    }
    
    int itemsToRemove = networkData.orderedItems.size() - m_maxCachedItems;
    
    for (int i = 0; i < itemsToRemove; ++i) {
        int lastIndex = networkData.orderedItems.size() - 1;
        const auto& itemToRemove = networkData.orderedItems[lastIndex];
        
        networkData.itemsByHash.remove(itemToRemove.tx_hash);
        networkData.existingHashes.remove(itemToRemove.tx_hash);
        networkData.orderedItems.removeAt(lastIndex);
    }
}

void DapHistoryManager::queueHistoryRequest(const HistoryRequest& request)
{
    QMutexLocker locker(&m_requestMutex);
    m_requestQueue.enqueue(request);
}

void DapHistoryManager::executeHistoryRequest(const HistoryRequest& request)
{
    QString requestKey = QString("%1:%2").arg(request.walletName, request.networkName);
    m_activeRequests.insert(requestKey);
    
    QVariantMap requestData = {
        {"walletName", request.walletName},
        {"networkName", request.networkName},
        {"walletAddress", request.walletAddress},
        {"offset", request.offset},
        {"limit", request.limit},
        {"incremental", request.isIncremental}
    };
    
    // Placeholder for actual request execution
    qDebug() << "[DapHistoryManager] Executing request for" << requestKey;
}

QString DapHistoryManager::getWalletAddress(const QString& walletName, const QString& networkName) const
{
    // Placeholder - would need integration with WalletsManager
    Q_UNUSED(walletName)
    Q_UNUSED(networkName)
    return QString();
}

bool DapHistoryManager::isWalletActive(const QString& walletName) const
{
    auto it = m_walletsHistory.find(walletName);
    return (it != m_walletsHistory.end() && it->isActive);
}

void DapHistoryManager::updateHistoryStats(const QString& walletName)
{
    auto& stats = m_historyStats[walletName];
    auto walletIt = m_walletsHistory.find(walletName);
    
    if (walletIt == m_walletsHistory.end()) {
        return;
    }
    
    stats.totalTransactions = 0;
    stats.totalNetworks = walletIt->networkData.size();
    stats.activeNetworks.clear();
    stats.lastUpdateTime = QDateTime::currentDateTime();
    
    for (const auto& networkData : walletIt->networkData) {
        stats.totalTransactions += networkData.totalLoadedCount;
    }
    
    emit historyStatsChanged(walletName);
}

QVariantMap DapHistoryManager::historyItemToVariant(const HistoryItem& item) const
{
    QVariantMap result;
    
    result["tx_hash"] = item.tx_hash;
    result["wallet_name"] = item.wallet_name;
    result["network"] = item.network;
    result["token"] = item.token;
    result["value"] = item.value;
    result["direction"] = item.direction;
    result["status"] = item.status;
    result["address"] = item.address;
    result["date"] = item.date;
    result["date_to_secs"] = item.date_to_secs;
    result["time"] = item.time;
    
    return result;
}

QList<DapHistoryManager::HistoryItem> DapHistoryManager::mergeAndDeduplicateData(
    const QList<HistoryItem>& existingData,
    const QList<HistoryItem>& newData)
{
    QSet<QString> existingHashes;
    existingHashes.reserve(existingData.size());
    
    for (const auto& item : existingData) {
        existingHashes.insert(item.tx_hash);
    }
    
    QList<HistoryItem> uniqueNewItems;
    uniqueNewItems.reserve(newData.size());
    
    for (const auto& item : newData) {
        if (!existingHashes.contains(item.tx_hash)) {
            uniqueNewItems.append(item);
            existingHashes.insert(item.tx_hash);
        }
    }
    
    QList<HistoryItem> mergedData = existingData;
    mergedData.append(uniqueNewItems);
    
    std::sort(mergedData.begin(), mergedData.end());
    
    return mergedData;
}

bool DapHistoryManager::isRequestInProgress(const QString& walletName, const QString& networkName) const
{
    QString requestKey = QString("%1:%2").arg(walletName, networkName);
    return m_activeRequests.contains(requestKey);
} 
