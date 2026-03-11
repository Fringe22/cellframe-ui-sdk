#pragma once

#include <QObject>
#include <QString>
#include <QStringList>
#include <QVector>
#include <QMap>
#include <QTimer>
#include <QMutex>
#include <QJsonArray>
#include <QDataStream>
#include <QJsonDocument>
#include "../handlers/CommandType.h"
#include "../handlers/DapAbstractCommand.h"

class DapDataManager;

/**
 * @brief Transaction queue controller
 * 
 * Manages a queue of pending transactions per wallet address.
 * Operations are stored as OperationContext which contains:
 * - commandName: for recreating command via factory
 * - userParams: original user parameters (immutable)
 * - sessionId: for session lookup on restore
 * - All wallet enrichment data (address, fee, etc.)
 * 
 * On restore:
 * 1. Load OperationContext from disk
 * 2. Find session via SessionRegistry::findSession(sessionId)
 * 3. If session not found (disconnected) - cancel operation
 * 4. Otherwise recreate command and execute
 */
class DapTransactionQueueController: public QObject
{
    Q_OBJECT

public:
    /// Use OperationContext as the queue item - contains everything needed
    using QueuedOperation = OperationContext;
    
    enum class RemovalReason: quint8
    {
        Unknown = 0,
        NoHash,
        InvalidHash,
        CreationFailed,
        ManualRequest,
        InsufficientFunds,
        LedgerCleanup,
        Timeout,
        MempoolLeft,
        SessionClosed    ///< Session was closed/disconnected, operation cancelled
    };

    /// Removed operation record for history/audit
    struct RemovedOperation
    {
        QString commandName;
        QString queueHash;
        QString sessionId;
        QString txHash;         ///< If was executed
        QString walletAddress;
        qint64 createdAt = 0;
        qint64 removedAt = 0;
        RemovalReason reason = RemovalReason::Unknown;
    };

private:
    DapTransactionQueueController(QObject *parent = nullptr);
    ~DapTransactionQueueController();
    static DapTransactionQueueController* s_instance;
    
public:
    //  walletAddr -> list of queued operations
    using QueueStack = QMap<QString, QVector<QueuedOperation>>;
    using RemovedHistory = QMap<QString, QVector<RemovedOperation>>;

    static DapTransactionQueueController* getTransactionController();
    static void deleteTransactionController();
    
    /**
     * @brief Set data manager for node configuration access
     * Must be called before processing queued operations
     */
    void setDataManager(DapDataManager* dataManager) { m_dataManager = dataManager; }

    /// Check if wallet queue is ready (no pending tx with hash)
    bool isReady(const QString& walletAddr);
    
    /// Update operation with tx hash after execution
    void setTransactionHash(const QString& walletAddr, const QString& hash);
    
    /// Add new operation to queue
    void addOperation(const QueuedOperation& op, bool signalUpdate = false);

    /// Clear current (first) operation from wallet queue
    void clearCurrentOperation(const QString& walletAddr, RemovalReason reason = RemovalReason::Unknown);

    void addCommandWithoutInfoWallet(const QString& commandName);

    QJsonObject tryRemoveTransactions(const QVariant &transactions);

    const QueueStack& getQueue() const { return m_queue; }
    const RemovedHistory& getRemovedHistory() const { return m_removedHistory; }
    
    static QString removalReasonToString(RemovalReason reason);
    static int removalReasonToCode(RemovalReason reason);
    
    QJsonArray getHistoryInfo(const QString& addr);
    QVector<Command::QueueInfoConteiner> getTransactionsInfo(const QString& addr);

    void setPathToSaves(const QString& path, bool deferLoading = false);
    
    /// Load queue from disk (call after Web3 sessions are initialized)
    void loadQueue();
    
signals:
    void queueUpdated(const QString& addr);
    
public slots:
    void transactionDataReceived(const QVariant& requestData);
    void walletInfoReceived(const QVariant& requestData);

    void updateInfoTransaction(const QString& walletAddr, const QString& hash, const QString& ladgerTs);
    
    /// Add external operation detected from mempool (in-memory only, not persisted)
    void addExternalMempoolOperation(const QString& walletAddr, const QString& txHash, 
                                      const QString& network, const QString& commandName = "ExternalTransaction");
    
    /// Remove external operations for wallet (when mempool clears)
    void clearExternalOperations(const QString& walletAddr);
    
    void onInit();

    /// Handle transaction result (legacy - extracts wallet from response)
    void createTransactionRespond(const QVariant& rcvData);
    
    /// Handle transaction result with operation context
    void createTransactionRespond(const QVariant& rcvData, const QueuedOperation& op);
    
private slots:
    void updateInfoHash();
    void executeNextOperation(const QString& walletAddr);
    
private:
    void tryStartTransactions();
    void saveToFile();
    void loadFromFile();
    void saveRemovedHistory();
    void loadRemovedHistory();

    QJsonDocument getJsonQueue() const;
    void queueFromJson(const QJsonDocument& document);
    QJsonDocument getRemovedHistoryJson() const;
    void removedHistoryFromJson(const QJsonDocument& document);
    bool pruneRemovedHistory();
    void recordRemovedOperation(const QString& walletAddr, const QueuedOperation& op, RemovalReason reason);
    void tryUpdateInfo(const QString& addr = "");

    bool isCurrentTransaction(const QString& walletAddr, const QString& hash) const;
    
private:
    DapDataManager* m_dataManager = nullptr;
    QTimer* m_requestTimer;
    QMutex m_mutex;
    QString m_pathToSave;
    QStringList m_notChangeWalletInfoList;

    QueueStack m_queue;
    RemovedHistory m_removedHistory;

    const QRegularExpression REGULAR_HASH = QRegularExpression(R"(0x[a-fA-F0-9])");

    const QString FILE_NAME = "DapTrQueue.bin";
    const QString REMOVED_FILE_NAME = "DapTrQueueRemoved.bin";
    const QString MEMPOOL_CHECK_COMMAND = "MempoolCheckCommand";

    const qint64 TIMEOUT_TRANSACTION = 3600;  // 1 hour in seconds (was ms, caused unit mismatch)
    const int TIMEOUT_REQUEST = 5000;
    const qint64 REMOVED_HISTORY_RETENTION_SECS = 7 * 24 * 3600;
};
