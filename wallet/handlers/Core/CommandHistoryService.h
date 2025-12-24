/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef COMMAND_HISTORY_SERVICE_H
#define COMMAND_HISTORY_SERVICE_H

#include "CommandHistoryEntry.h"
#include <QObject>
#include <QMutex>
#include <QList>
#include <QMap>
#include <functional>

// Forward declaration - OperationContext is in global namespace (Helpers/)
struct OperationContext;

namespace CommandExecution {

// Forward declarations
class IExecutionSession;

/**
 * @brief Ring buffer service for command execution history
 * 
 * Stores last N command executions with full context.
 * Thread-safe. Can be persisted to disk on demand.
 * 
 * Usage:
 * @code
 * // In AppCommandDispatcher::processRequest():
 * int idx = CommandHistoryService::instance()->recordStart(request, opContext);
 * 
 * // In completion callback:
 * CommandHistoryService::instance()->recordCompletion(idx, success, response);
 * 
 * // Query history:
 * auto history = CommandHistoryService::instance()->getHistory();
 * auto recent = CommandHistoryService::instance()->getRecentHistory(10);
 * @endcode
 */
class CommandHistoryService : public QObject {
    Q_OBJECT
    
public:
    static constexpr int DEFAULT_HISTORY_SIZE = 100;
    static constexpr int MAX_RESPONSE_SIZE = 4096;  ///< Truncate large responses
    
    /**
     * @brief Get singleton instance
     */
    static CommandHistoryService* instance();
    
    // ==================== Recording ====================
    
    /**
     * @brief Record command execution start
     * 
     * Called when command is dispatched. Returns tracking index
     * that must be passed to recordCompletion().
     * 
     * @param requestId Unique request identifier
     * @param commandName Command class name
     * @param params Command parameters
     * @param session Execution session (can be null)
     * @param opContext Operation context (optional, for additional data)
     * @return Tracking index for recordCompletion()
     */
    int recordStart(const QString& requestId,
                    const QString& commandName,
                    const QVariantMap& params,
                    IExecutionSession* session,
                    const OperationContext* opContext = nullptr);
    
    /**
     * @brief Record command completion (success)
     * 
     * @param trackingIndex Index from recordStart()
     * @param response Command response
     * @param txHash Transaction hash if applicable
     */
    void recordSuccess(int trackingIndex,
                       const QVariant& response,
                       const QString& txHash = QString());
    
    /**
     * @brief Record command completion (error)
     * 
     * @param trackingIndex Index from recordStart()
     * @param errorCode Error code
     * @param errorMessage Error message
     */
    void recordError(int trackingIndex,
                     int errorCode,
                     const QString& errorMessage);
    
    /**
     * @brief Record command completion (generic)
     * 
     * @param trackingIndex Index from recordStart()
     * @param success Whether command succeeded
     * @param response Command response
     * @param errorCode Error code (if failed)
     * @param errorMessage Error message (if failed)
     * @param txHash Transaction hash (if applicable)
     */
    void recordCompletion(int trackingIndex,
                          bool success,
                          const QVariant& response,
                          int errorCode = 0,
                          const QString& errorMessage = QString(),
                          const QString& txHash = QString());
    
    // ==================== Access ====================
    
    /**
     * @brief Get all history entries (newest first)
     */
    QList<CommandHistoryEntry> getHistory() const;
    
    /**
     * @brief Get last N entries (newest first)
     */
    QList<CommandHistoryEntry> getRecentHistory(int count) const;
    
    /**
     * @brief Get entries filtered by session ID
     */
    QList<CommandHistoryEntry> getHistoryBySession(const QString& sessionId) const;
    
    /**
     * @brief Get entries filtered by command name
     */
    QList<CommandHistoryEntry> getHistoryByCommand(const QString& commandName) const;
    
    /**
     * @brief Get entry by request ID
     * @return Entry or empty entry if not found
     */
    CommandHistoryEntry getByRequestId(const QString& requestId) const;
    
    /**
     * @brief Get number of entries in history
     */
    int count() const;
    
    /**
     * @brief Check if history is empty
     */
    bool isEmpty() const;
    
    /**
     * @brief Clear all history
     */
    void clear();
    
    // ==================== Configuration ====================
    
    /**
     * @brief Set maximum history size
     * 
     * If current size exceeds new max, oldest entries are removed.
     */
    void setMaxSize(int size);
    
    /**
     * @brief Get maximum history size
     */
    int maxSize() const { return m_maxSize; }
    
    // ==================== Persistence ====================
    
    /**
     * @brief Save history to JSON file
     * @return true on success
     */
    bool saveToFile(const QString& filePath) const;
    
    /**
     * @brief Load history from JSON file
     * @return true on success
     */
    bool loadFromFile(const QString& filePath);
    
    // ==================== Debugging ====================
    
    /**
     * @brief Get history as JSON array (for debugging/export)
     */
    QJsonArray toJsonArray() const;
    
    /**
     * @brief Get history as QVariantList (for QML)
     */
    QVariantList toVariantList() const;
    
signals:
    /**
     * @brief Emitted when new entry is added
     */
    void entryAdded(const CommandHistoryEntry& entry);
    
    /**
     * @brief Emitted when entry is completed
     */
    void entryCompleted(const QString& requestId, bool success);
    
    /**
     * @brief Emitted when history is cleared
     */
    void historyCleared();
    
private:
    explicit CommandHistoryService(QObject* parent = nullptr);
    ~CommandHistoryService() = default;
    
    // Disable copy
    CommandHistoryService(const CommandHistoryService&) = delete;
    CommandHistoryService& operator=(const CommandHistoryService&) = delete;
    
    /**
     * @brief Add entry to ring buffer
     * @return Buffer index where entry was stored
     */
    int addEntry(const CommandHistoryEntry& entry);
    
    /**
     * @brief Find entry index by tracking index
     * @return Buffer index or -1 if not found
     */
    int findByTrackingIndex(int trackingIndex) const;
    
    /**
     * @brief Truncate response if too large
     */
    static QVariant truncateResponse(const QVariant& response);
    
    /**
     * @brief Convert SessionSource enum to string
     */
    static QString sessionSourceToString(int source);
    
private:
    mutable QMutex m_mutex;
    
    QList<CommandHistoryEntry> m_entries;   ///< Ring buffer storage
    int m_maxSize = DEFAULT_HISTORY_SIZE;   ///< Maximum entries
    
    int m_nextTrackingIndex = 1;            ///< Next tracking index to assign
    QMap<int, int> m_trackingToBuffer;      ///< trackingIndex → buffer position
};

} // namespace CommandExecution

#endif // COMMAND_HISTORY_SERVICE_H


