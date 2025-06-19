#pragma once

#include "DapAbstractDataManager.h"
#include <QObject>
#include <QTimer>
#include <QHash>
#include <QSet>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QQueue>
#include <QMutex>

class DapHistoryManager : public DapAbstractDataManager
{
    Q_OBJECT

public:
    explicit DapHistoryManager(DapDataManager *dataManager);
    ~DapHistoryManager();

    // Data structures for optimized history management
    struct HistoryItem {
        QString tx_hash;
        QString wallet_name;
        QString network;
        QString token;
        QString value;
        QString direction;
        QString status;
        QString address;
        QString date;
        qint64 date_to_secs;
        QString time;
        QString fee;
        QString fee_token;
        QString fee_net;
        QString fee_validator;
        QString queue_hash;
        QString atom;
        QString tx_status;
        QString wallet_addr;
        QString m_value;
        QString m_token;
        QString m_direction;
        QString x_value;
        QString x_token;
        QString x_direction;
        
        // Comparison operator for sorting
        bool operator<(const HistoryItem& other) const {
            return date_to_secs > other.date_to_secs; // Newest first
        }
    };

    struct NetworkHistoryData {
        // Hash-based storage for fast lookup and deduplication
        QHash<QString, HistoryItem> itemsByHash;        // tx_hash -> Item
        QSet<QString> existingHashes;                   // Quick existence check
        QList<HistoryItem> orderedItems;                // Ordered list for display
        QByteArray lastResponseCache;                   // Cache of last server response
        int totalLoadedCount = 0;                       // Total number of loaded items
        int lastOffset = 0;                            // Last requested offset for pagination
        bool hasMoreData = true;                       // Flag indicating if more data available
        bool isLoading = false;                        // Currently loading flag
        QDateTime lastUpdateTime;                      // Last update timestamp
    };

    struct WalletHistoryData {
        QMap<QString, NetworkHistoryData> networkData; // network -> NetworkHistoryData
        QString currentNetwork;                        // Currently active network
        bool isActive = false;                        // Is this wallet currently active
    };

    // Public API
    Q_INVOKABLE void loadHistoryChunk(const QString& walletName, 
                                      const QString& networkName, 
                                      int offset = 0, 
                                      int limit = 50);
    
    Q_INVOKABLE bool hasMoreData(const QString& walletName, 
                                 const QString& networkName) const;
    
    Q_INVOKABLE int getTotalLoadedCount(const QString& walletName, 
                                        const QString& networkName) const;
    
    Q_INVOKABLE bool isLoading(const QString& walletName, 
                               const QString& networkName) const;
    
    Q_INVOKABLE QVariantList getHistoryForNetwork(const QString& walletName, 
                                                  const QString& networkName, 
                                                  int maxItems = -1) const;
    
    Q_INVOKABLE QVariantList getRecentHistory(const QString& walletName, 
                                              int maxItems = 20) const;
    
    Q_INVOKABLE QVariantList getAllHistory(const QString& walletName) const;
    
    Q_INVOKABLE void refreshHistory(const QString& walletName, 
                                    const QString& networkName = QString());
    
    Q_INVOKABLE void clearHistoryCache(const QString& walletName = QString());
    
    Q_INVOKABLE QVariantMap getHistoryStats(const QString& walletName) const;

    // Configuration
    void setDefaultChunkSize(int size) { m_defaultChunkSize = size; }
    void setMaxCachedItems(int maxItems) { m_maxCachedItems = maxItems; }
    void setAutoRefreshInterval(int seconds) { m_autoRefreshInterval = seconds; }
    
    // Override base class methods
    void updateData() override;
    void cleareData() override;

signals:
    void historyDataLoaded(const QString& walletName, 
                          const QString& networkName, 
                          int newItemsCount);
    
    void historyLoadingStarted(const QString& walletName, 
                              const QString& networkName);
    
    void historyLoadingFinished(const QString& walletName, 
                               const QString& networkName, 
                               bool success);
    
    void newTransactionDetected(const QString& walletName, 
                               const QString& networkName, 
                               const QString& txHash);
    
    void historyStatsChanged(const QString& walletName);

protected:
    void initManager() override;
    
private slots:
    void processHistoryResponse(const QVariant& rcvData);
    void autoRefreshTimeout();
    void processQueuedRequests();
    
private:
    // Data processing methods
    QList<HistoryItem> parseHistoryFromJson(const QJsonArray& historyArray);
    HistoryItem parseHistoryItemFromJson(const QJsonObject& itemObj);
    
    QList<HistoryItem> mergeAndDeduplicateData(const QList<HistoryItem>& existingData,
                                               const QList<HistoryItem>& newData);
    
    QList<HistoryItem> findNewItems(const QSet<QString>& existingHashes,
                                    const QList<HistoryItem>& newData);
    
    void updateNetworkData(const QString& walletName,
                          const QString& networkName,
                          const QList<HistoryItem>& newItems,
                          bool isIncrementalUpdate = true);
    
    void trimCacheIfNeeded(NetworkHistoryData& networkData);
    
    // Request management
    struct HistoryRequest {
        QString walletName;
        QString networkName;
        QString walletAddress;
        int offset;
        int limit;
        bool isIncremental;
        QDateTime requestTime;
    };
    
    void queueHistoryRequest(const HistoryRequest& request);
    void executeHistoryRequest(const HistoryRequest& request);
    bool isRequestInProgress(const QString& walletName, const QString& networkName) const;
    
    // Utility methods
    QString getWalletAddress(const QString& walletName, const QString& networkName) const;
    bool isWalletActive(const QString& walletName) const;
    void updateHistoryStats(const QString& walletName);
    QVariantMap historyItemToVariant(const HistoryItem& item) const;
    
private:
    // Data storage
    QMap<QString, WalletHistoryData> m_walletsHistory;  // walletName -> WalletHistoryData
    
    // Request management
    QQueue<HistoryRequest> m_requestQueue;
    QSet<QString> m_activeRequests;  // "walletName:networkName" format
    QMutex m_requestMutex;
    
    // Timers
    QTimer* m_autoRefreshTimer;
    QTimer* m_requestQueueTimer;
    
    // Configuration
    int m_defaultChunkSize = 50;
    int m_maxCachedItems = 1000;
    int m_autoRefreshInterval = 60; // seconds
    int m_maxConcurrentRequests = 3;
    int m_requestQueueProcessInterval = 100; // milliseconds
    
    // Statistics
    struct HistoryStats {
        int totalTransactions = 0;
        int totalNetworks = 0;
        QDateTime lastUpdateTime;
        QStringList activeNetworks;
    };
    QMap<QString, HistoryStats> m_historyStats; // walletName -> stats
}; 