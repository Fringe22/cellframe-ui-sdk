/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "CommandHistoryService.h"
#include "IExecutionSession.h"
#include "Helpers/OperationContext.h"
#include "Helpers/CommandKeys.h"

#include <QDebug>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QMutexLocker>
#include <QDateTime>

#define LOG_TAG "[CommandHistoryService]"

namespace CommandExecution {

CommandHistoryService* CommandHistoryService::instance() {
    static CommandHistoryService service;
    return &service;
}

CommandHistoryService::CommandHistoryService(QObject* parent)
    : QObject(parent)
{
    qInfo() << LOG_TAG << "Initialized with max size:" << m_maxSize;
}

// ==================== Recording ====================

int CommandHistoryService::recordStart(const QString& requestId,
                                        const QString& commandName,
                                        const QVariantMap& params,
                                        IExecutionSession* session,
                                        const OperationContext* opContext)
{
    CommandHistoryEntry entry;
    int trackingIndex;
    int bufferIndex;
    
    {
        QMutexLocker locker(&m_mutex);
        
        // Identification
        entry.requestId = requestId;
        entry.commandName = commandName;
        
        // Timing - start now
        entry.timestampStart = QDateTime::currentMSecsSinceEpoch();
        
        // Parameters
        entry.params = params;
        
        // Extract from params if available
        entry.network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
        entry.walletAddress = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();
        
        // From operation context if provided
        if (opContext) {
            entry.queueHash = opContext->queueHash;
            entry.nodeUrl = opContext->nodeUrl;
            entry.nodeMode = opContext->nodeMode;
            if (entry.walletAddress.isEmpty()) {
                entry.walletAddress = opContext->walletAddress;
            }
        }
        
        // Session data
        if (session) {
            entry.sessionId = session->sessionId();
            entry.sessionSource = sessionSourceToString(static_cast<int>(session->source()));
            entry.sessionDisplayName = session->displayName();
            entry.peerMetadata = session->peerMetadata();
        } else {
            entry.sessionId = "unknown";
            entry.sessionSource = "Unknown";
            entry.sessionDisplayName = "Unknown Session";
        }
        
        // Not completed yet
        entry.completed = false;
        entry.success = false;
        
        // Assign tracking index
        trackingIndex = m_nextTrackingIndex++;
        
        // Add to ring buffer
        bufferIndex = addEntry(entry);
        
        // Map tracking index to buffer position
        m_trackingToBuffer[trackingIndex] = bufferIndex;
    }
    // Mutex released here
    
    qDebug() << LOG_TAG << "Recorded start:" << requestId 
             << "command:" << commandName
             << "tracking:" << trackingIndex
             << "buffer:" << bufferIndex;
    
    // Emit signal AFTER mutex is released to avoid deadlock
    emit entryAdded(entry);
    
    return trackingIndex;
}

void CommandHistoryService::recordSuccess(int trackingIndex,
                                           const QVariant& response,
                                           const QString& txHash)
{
    recordCompletion(trackingIndex, true, response, 0, QString(), txHash);
}

void CommandHistoryService::recordError(int trackingIndex,
                                         int errorCode,
                                         const QString& errorMessage)
{
    recordCompletion(trackingIndex, false, QVariant(), errorCode, errorMessage, QString());
}

void CommandHistoryService::recordCompletion(int trackingIndex,
                                              bool success,
                                              const QVariant& response,
                                              int errorCode,
                                              const QString& errorMessage,
                                              const QString& txHash)
{
    QMutexLocker locker(&m_mutex);
    
    int bufferIndex = findByTrackingIndex(trackingIndex);
    if (bufferIndex < 0) {
        qWarning() << LOG_TAG << "Cannot find entry for tracking index:" << trackingIndex;
        return;
    }
    
    if (bufferIndex >= m_entries.size()) {
        qWarning() << LOG_TAG << "Buffer index out of range:" << bufferIndex;
        return;
    }
    
    CommandHistoryEntry& entry = m_entries[bufferIndex];
    
    // Timing
    entry.timestampEnd = QDateTime::currentMSecsSinceEpoch();
    entry.durationMs = entry.timestampEnd - entry.timestampStart;
    
    // Result
    entry.completed = true;
    entry.success = success;
    entry.errorCode = errorCode;
    entry.errorMessage = errorMessage;
    entry.txHash = txHash;
    
    // Truncate large responses
    entry.response = truncateResponse(response);
    
    // Remove tracking mapping (no longer needed)
    m_trackingToBuffer.remove(trackingIndex);
    
    QString requestId = entry.requestId;
    
    qDebug() << LOG_TAG << "Recorded completion:" << requestId
             << "success:" << success
             << "duration:" << entry.durationMs << "ms";
    
    locker.unlock();
    
    emit entryCompleted(requestId, success);
}

// ==================== Access ====================

QList<CommandHistoryEntry> CommandHistoryService::getHistory() const
{
    QMutexLocker locker(&m_mutex);
    
    // Return newest first
    QList<CommandHistoryEntry> result;
    result.reserve(m_entries.size());
    
    for (int i = m_entries.size() - 1; i >= 0; --i) {
        result.append(m_entries[i]);
    }
    
    return result;
}

QList<CommandHistoryEntry> CommandHistoryService::getRecentHistory(int count) const
{
    QMutexLocker locker(&m_mutex);
    
    QList<CommandHistoryEntry> result;
    int actualCount = qMin(count, m_entries.size());
    result.reserve(actualCount);
    
    // Return newest first
    for (int i = m_entries.size() - 1; i >= 0 && result.size() < count; --i) {
        result.append(m_entries[i]);
    }
    
    return result;
}

QList<CommandHistoryEntry> CommandHistoryService::getHistoryBySession(const QString& sessionId) const
{
    QMutexLocker locker(&m_mutex);
    
    QList<CommandHistoryEntry> result;
    
    for (int i = m_entries.size() - 1; i >= 0; --i) {
        if (m_entries[i].sessionId == sessionId) {
            result.append(m_entries[i]);
        }
    }
    
    return result;
}

QList<CommandHistoryEntry> CommandHistoryService::getHistoryByCommand(const QString& commandName) const
{
    QMutexLocker locker(&m_mutex);
    
    QList<CommandHistoryEntry> result;
    
    for (int i = m_entries.size() - 1; i >= 0; --i) {
        if (m_entries[i].commandName == commandName) {
            result.append(m_entries[i]);
        }
    }
    
    return result;
}

CommandHistoryEntry CommandHistoryService::getByRequestId(const QString& requestId) const
{
    QMutexLocker locker(&m_mutex);
    
    for (const auto& entry : m_entries) {
        if (entry.requestId == requestId) {
            return entry;
        }
    }
    
    return CommandHistoryEntry();  // Empty entry
}

int CommandHistoryService::count() const
{
    QMutexLocker locker(&m_mutex);
    return m_entries.size();
}

bool CommandHistoryService::isEmpty() const
{
    QMutexLocker locker(&m_mutex);
    return m_entries.isEmpty();
}

void CommandHistoryService::clear()
{
    QMutexLocker locker(&m_mutex);
    
    m_entries.clear();
    m_trackingToBuffer.clear();
    m_nextTrackingIndex = 1;
    
    qInfo() << LOG_TAG << "History cleared";
    
    locker.unlock();
    
    emit historyCleared();
}

// ==================== Configuration ====================

void CommandHistoryService::setMaxSize(int size)
{
    QMutexLocker locker(&m_mutex);
    
    if (size < 1) {
        qWarning() << LOG_TAG << "Invalid max size:" << size << ", using 1";
        size = 1;
    }
    
    m_maxSize = size;
    
    // Remove excess entries (oldest first)
    while (m_entries.size() > m_maxSize) {
        m_entries.removeFirst();
    }
    
    // Rebuild tracking map with new indices
    QMap<int, int> newMap;
    for (auto it = m_trackingToBuffer.begin(); it != m_trackingToBuffer.end(); ++it) {
        int newIndex = it.value() - (m_entries.size() - m_maxSize);
        if (newIndex >= 0) {
            newMap[it.key()] = newIndex;
        }
    }
    m_trackingToBuffer = newMap;
    
    qInfo() << LOG_TAG << "Max size set to:" << m_maxSize;
}

// ==================== Persistence ====================

bool CommandHistoryService::saveToFile(const QString& filePath) const
{
    QMutexLocker locker(&m_mutex);
    
    QJsonArray array = toJsonArray();
    
    locker.unlock();
    
    QJsonDocument doc(array);
    QFile file(filePath);
    
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << LOG_TAG << "Cannot open file for writing:" << filePath;
        return false;
    }
    
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    
    qInfo() << LOG_TAG << "Saved" << array.size() << "entries to:" << filePath;
    return true;
}

bool CommandHistoryService::loadFromFile(const QString& filePath)
{
    QFile file(filePath);
    
    if (!file.exists()) {
        qDebug() << LOG_TAG << "File does not exist:" << filePath;
        return false;
    }
    
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << LOG_TAG << "Cannot open file for reading:" << filePath;
        return false;
    }
    
    QByteArray data = file.readAll();
    file.close();
    
    QJsonParseError error;
    QJsonDocument doc = QJsonDocument::fromJson(data, &error);
    
    if (error.error != QJsonParseError::NoError) {
        qWarning() << LOG_TAG << "JSON parse error:" << error.errorString();
        return false;
    }
    
    if (!doc.isArray()) {
        qWarning() << LOG_TAG << "Expected JSON array in file";
        return false;
    }
    
    QMutexLocker locker(&m_mutex);
    
    m_entries.clear();
    m_trackingToBuffer.clear();
    
    QJsonArray array = doc.array();
    for (const QJsonValue& value : array) {
        if (value.isObject()) {
            CommandHistoryEntry entry = CommandHistoryEntry::fromJson(value.toObject());
            if (m_entries.size() < m_maxSize) {
                m_entries.append(entry);
            }
        }
    }
    
    qInfo() << LOG_TAG << "Loaded" << m_entries.size() << "entries from:" << filePath;
    return true;
}

// ==================== Debugging ====================

QJsonArray CommandHistoryService::toJsonArray() const
{
    QMutexLocker locker(&m_mutex);
    
    QJsonArray array;
    for (const auto& entry : m_entries) {
        array.append(entry.toJson());
    }
    
    return array;
}

QVariantList CommandHistoryService::toVariantList() const
{
    QMutexLocker locker(&m_mutex);
    
    QVariantList list;
    list.reserve(m_entries.size());
    
    // Newest first
    for (int i = m_entries.size() - 1; i >= 0; --i) {
        list.append(m_entries[i].toVariantMap());
    }
    
    return list;
}

// ==================== Private ====================

int CommandHistoryService::addEntry(const CommandHistoryEntry& entry)
{
    // Caller must hold m_mutex
    // NOTE: Does NOT emit signal - caller must emit after releasing mutex to avoid deadlock
    
    // Ring buffer behavior
    if (m_entries.size() >= m_maxSize) {
        // Remove oldest entry
        m_entries.removeFirst();
        
        // Shift all buffer indices in tracking map
        QMap<int, int> newMap;
        for (auto it = m_trackingToBuffer.begin(); it != m_trackingToBuffer.end(); ++it) {
            int newIndex = it.value() - 1;
            if (newIndex >= 0) {
                newMap[it.key()] = newIndex;
            }
        }
        m_trackingToBuffer = newMap;
    }
    
    m_entries.append(entry);
    
    // Signal emitted by caller AFTER mutex is released
    
    return m_entries.size() - 1;
}

int CommandHistoryService::findByTrackingIndex(int trackingIndex) const
{
    // Caller must hold m_mutex
    return m_trackingToBuffer.value(trackingIndex, -1);
}

QVariant CommandHistoryService::truncateResponse(const QVariant& response)
{
    // If response is a string or byte array, truncate if too large
    if (response.typeId() == QMetaType::QString) {
        QString str = response.toString();
        if (str.size() > MAX_RESPONSE_SIZE) {
            return str.left(MAX_RESPONSE_SIZE) + "... [truncated]";
        }
        return response;
    }
    
    if (response.typeId() == QMetaType::QByteArray) {
        QByteArray bytes = response.toByteArray();
        if (bytes.size() > MAX_RESPONSE_SIZE) {
            return bytes.left(MAX_RESPONSE_SIZE) + "... [truncated]";
        }
        return response;
    }
    
    // For other types, just return as-is
    return response;
}

QString CommandHistoryService::sessionSourceToString(int source)
{
    switch (static_cast<SessionSource>(source)) {
        case SessionSource::UI:       return "UI";
        case SessionSource::Web3Http: return "Web3Http";
        case SessionSource::Web3WC:   return "Web3WC";
        case SessionSource::Internal: return "Internal";
        case SessionSource::Script:   return "Script";
        default:                      return "Unknown";
    }
}

} // namespace CommandExecution
