/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef COMMAND_HISTORY_SERVICE_H
#define COMMAND_HISTORY_SERVICE_H

#include "CommandHistoryEntry.h"
#include <mutex>
#include <vector>
#include <map>
#include <functional>
#include <string>

struct OperationContext;

namespace CommandExecution {

class IExecutionSession;

/**
 * @brief Ring buffer service for command execution history
 *
 * Thread-safe. Can be persisted to disk on demand.
 */
class CommandHistoryService
{
public:
    static constexpr int DEFAULT_HISTORY_SIZE = 100;
    static constexpr int MAX_RESPONSE_SIZE = 4096;

    static CommandHistoryService* instance();

    // ==================== Recording ====================

    int recordStart(const std::string& requestId,
                    const std::string& commandName,
                    const DapJsonObject& params,
                    IExecutionSession* session,
                    const OperationContext* opContext = nullptr);

    void recordSuccess(int trackingIndex,
                       const DapJsonValue& response,
                       const std::string& txHash = {});

    void recordError(int trackingIndex,
                     int errorCode,
                     const std::string& errorMessage);

    void recordCompletion(int trackingIndex,
                          bool success,
                          const DapJsonValue& response,
                          int errorCode = 0,
                          const std::string& errorMessage = {},
                          const std::string& txHash = {});

    // ==================== Access ====================

    std::vector<CommandHistoryEntry> getHistory() const;
    std::vector<CommandHistoryEntry> getRecentHistory(int count) const;
    std::vector<CommandHistoryEntry> getHistoryBySession(const std::string& sessionId) const;
    std::vector<CommandHistoryEntry> getHistoryByCommand(const std::string& commandName) const;
    CommandHistoryEntry getByRequestId(const std::string& requestId) const;
    int count() const;
    bool isEmpty() const;
    void clear();

    // ==================== Configuration ====================

    void setMaxSize(int size);
    int maxSize() const { return m_maxSize; }

    // ==================== Persistence ====================

    bool saveToFile(const std::string& filePath) const;
    bool loadFromFile(const std::string& filePath);

    // ==================== Debugging ====================

    DapJsonArray toJsonArray() const;

    // Callbacks (replaces Qt signals)
    using EntryAddedCb = std::function<void(const CommandHistoryEntry&)>;
    using EntryCompletedCb = std::function<void(const std::string& requestId, bool success)>;
    using HistoryClearedCb = std::function<void()>;

    void setOnEntryAdded(EntryAddedCb cb) { m_onEntryAdded = std::move(cb); }
    void setOnEntryCompleted(EntryCompletedCb cb) { m_onEntryCompleted = std::move(cb); }
    void setOnHistoryCleared(HistoryClearedCb cb) { m_onHistoryCleared = std::move(cb); }

private:
    CommandHistoryService();
    ~CommandHistoryService() = default;

    CommandHistoryService(const CommandHistoryService&) = delete;
    CommandHistoryService& operator=(const CommandHistoryService&) = delete;

    int addEntry(const CommandHistoryEntry& entry);
    int findByTrackingIndex(int trackingIndex) const;
    static DapJsonValue truncateResponse(const DapJsonValue& response);
    static std::string sessionSourceToString(int source);

    mutable std::mutex m_mutex;

    std::vector<CommandHistoryEntry> m_entries;
    int m_maxSize = DEFAULT_HISTORY_SIZE;

    int m_nextTrackingIndex = 1;
    std::map<int, int> m_trackingToBuffer;

    EntryAddedCb m_onEntryAdded;
    EntryCompletedCb m_onEntryCompleted;
    HistoryClearedCb m_onHistoryCleared;
};

} // namespace CommandExecution

#endif // COMMAND_HISTORY_SERVICE_H
