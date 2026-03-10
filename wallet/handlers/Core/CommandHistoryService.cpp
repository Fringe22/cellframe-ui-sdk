/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "CommandHistoryService.h"
#include "IExecutionSession.h"
#include "Helpers/OperationContext.h"
#include "Helpers/CommandKeys.h"

#include <DapLogCpp/DapLog.h>
#include <DapJsonCpp/DapJsonDocument.h>
#include <chrono>
#include <fstream>
#include <algorithm>

#define LOG_TAG "[CommandHistoryService]"

namespace CommandExecution {

static int64_t currentTimeMs()
{
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::system_clock::now().time_since_epoch()).count();
}

CommandHistoryService* CommandHistoryService::instance()
{
    static CommandHistoryService service;
    return &service;
}

CommandHistoryService::CommandHistoryService()
{
    dapInfo() << LOG_TAG << "Initialized with max size:" << m_maxSize;
}

// ==================== Recording ====================

int CommandHistoryService::recordStart(const std::string& requestId,
                                        const std::string& commandName,
                                        const DapJsonObject& params,
                                        IExecutionSession* session,
                                        const OperationContext* opContext)
{
    CommandHistoryEntry entry;
    int trackingIndex;
    int bufferIndex;

    {
        std::lock_guard<std::mutex> lk(m_mutex);

        entry.requestId = requestId;
        entry.commandName = commandName;
        entry.timestampStart = currentTimeMs();
        entry.params = params;

        if(params.contains(Dap::KeysParam::NETWORK_NAME))
            entry.network = params.value(Dap::KeysParam::NETWORK_NAME).toString();
        if(params.contains(Dap::KeysParam::WALLET_ADDRESS))
            entry.walletAddress = params.value(Dap::KeysParam::WALLET_ADDRESS).toString();

        if(opContext)
        {
            entry.queueHash = opContext->queueHash;
            entry.nodeUrl = opContext->nodeUrl;
            entry.nodeMode = opContext->nodeMode;
            if(entry.walletAddress.empty())
                entry.walletAddress = opContext->walletAddress;
        }

        if(session)
        {
            entry.sessionId = session->sessionId();
            entry.sessionSource = sessionSourceToString(static_cast<int>(session->source()));
            entry.sessionDisplayName = session->displayName();
            entry.peerMetadata = session->peerMetadata();
        }
        else
        {
            entry.sessionId = "unknown";
            entry.sessionSource = "Unknown";
            entry.sessionDisplayName = "Unknown Session";
        }

        entry.completed = false;
        entry.success = false;

        trackingIndex = m_nextTrackingIndex++;
        bufferIndex = addEntry(entry);
        m_trackingToBuffer[trackingIndex] = bufferIndex;
    }

    dapDebug() << LOG_TAG << "Recorded start:" << requestId
               << "command:" << commandName
               << "tracking:" << trackingIndex
               << "buffer:" << bufferIndex;

    if(m_onEntryAdded)
        m_onEntryAdded(entry);

    return trackingIndex;
}

void CommandHistoryService::recordSuccess(int trackingIndex,
                                           const DapJsonValue& response,
                                           const std::string& txHash)
{
    recordCompletion(trackingIndex, true, response, 0, {}, txHash);
}

void CommandHistoryService::recordError(int trackingIndex,
                                         int errorCode,
                                         const std::string& errorMessage)
{
    recordCompletion(trackingIndex, false, DapJsonValue(), errorCode, errorMessage, {});
}

void CommandHistoryService::recordCompletion(int trackingIndex,
                                              bool success,
                                              const DapJsonValue& response,
                                              int errorCode,
                                              const std::string& errorMessage,
                                              const std::string& txHash)
{
    std::string requestId;

    {
        std::lock_guard<std::mutex> lk(m_mutex);

        int bufferIndex = findByTrackingIndex(trackingIndex);
        if(bufferIndex < 0)
        {
            dapWarning() << LOG_TAG << "Cannot find entry for tracking index:" << trackingIndex;
            return;
        }

        if(bufferIndex >= static_cast<int>(m_entries.size()))
        {
            dapWarning() << LOG_TAG << "Buffer index out of range:" << bufferIndex;
            return;
        }

        CommandHistoryEntry& entry = m_entries[static_cast<size_t>(bufferIndex)];

        entry.timestampEnd = currentTimeMs();
        entry.durationMs = entry.timestampEnd - entry.timestampStart;
        entry.completed = true;
        entry.success = success;
        entry.errorCode = errorCode;
        entry.errorMessage = errorMessage;
        entry.txHash = txHash;
        entry.response = truncateResponse(response);

        m_trackingToBuffer.erase(trackingIndex);
        requestId = entry.requestId;
    }

    dapDebug() << LOG_TAG << "Recorded completion:" << requestId
               << "success:" << success;

    if(m_onEntryCompleted)
        m_onEntryCompleted(requestId, success);
}

// ==================== Access ====================

std::vector<CommandHistoryEntry> CommandHistoryService::getHistory() const
{
    std::lock_guard<std::mutex> lk(m_mutex);
    std::vector<CommandHistoryEntry> result;
    result.reserve(m_entries.size());
    for(auto it = m_entries.rbegin(); it != m_entries.rend(); ++it)
        result.push_back(*it);
    return result;
}

std::vector<CommandHistoryEntry> CommandHistoryService::getRecentHistory(int count) const
{
    std::lock_guard<std::mutex> lk(m_mutex);
    std::vector<CommandHistoryEntry> result;
    int actualCount = std::min(count, static_cast<int>(m_entries.size()));
    result.reserve(static_cast<size_t>(actualCount));
    for(auto it = m_entries.rbegin(); it != m_entries.rend() && static_cast<int>(result.size()) < count; ++it)
        result.push_back(*it);
    return result;
}

std::vector<CommandHistoryEntry> CommandHistoryService::getHistoryBySession(const std::string& sessionId) const
{
    std::lock_guard<std::mutex> lk(m_mutex);
    std::vector<CommandHistoryEntry> result;
    for(auto it = m_entries.rbegin(); it != m_entries.rend(); ++it)
    {
        if(it->sessionId == sessionId)
            result.push_back(*it);
    }
    return result;
}

std::vector<CommandHistoryEntry> CommandHistoryService::getHistoryByCommand(const std::string& commandName) const
{
    std::lock_guard<std::mutex> lk(m_mutex);
    std::vector<CommandHistoryEntry> result;
    for(auto it = m_entries.rbegin(); it != m_entries.rend(); ++it)
    {
        if(it->commandName == commandName)
            result.push_back(*it);
    }
    return result;
}

CommandHistoryEntry CommandHistoryService::getByRequestId(const std::string& requestId) const
{
    std::lock_guard<std::mutex> lk(m_mutex);
    for(const auto& entry : m_entries)
    {
        if(entry.requestId == requestId)
            return entry;
    }
    return CommandHistoryEntry();
}

int CommandHistoryService::count() const
{
    std::lock_guard<std::mutex> lk(m_mutex);
    return static_cast<int>(m_entries.size());
}

bool CommandHistoryService::isEmpty() const
{
    std::lock_guard<std::mutex> lk(m_mutex);
    return m_entries.empty();
}

void CommandHistoryService::clear()
{
    {
        std::lock_guard<std::mutex> lk(m_mutex);
        m_entries.clear();
        m_trackingToBuffer.clear();
        m_nextTrackingIndex = 1;
    }

    dapInfo() << LOG_TAG << "History cleared";

    if(m_onHistoryCleared)
        m_onHistoryCleared();
}

// ==================== Configuration ====================

void CommandHistoryService::setMaxSize(int size)
{
    std::lock_guard<std::mutex> lk(m_mutex);

    if(size < 1)
    {
        dapWarning() << LOG_TAG << "Invalid max size:" << size << ", using 1";
        size = 1;
    }

    m_maxSize = size;

    while(static_cast<int>(m_entries.size()) > m_maxSize)
    {
        m_entries.erase(m_entries.begin());
    }

    std::map<int, int> newMap;
    for(auto it = m_trackingToBuffer.begin(); it != m_trackingToBuffer.end(); ++it)
    {
        int newIndex = it->second - (static_cast<int>(m_entries.size()) - m_maxSize);
        if(newIndex >= 0)
            newMap[it->first] = newIndex;
    }
    m_trackingToBuffer = newMap;

    dapInfo() << LOG_TAG << "Max size set to:" << m_maxSize;
}

// ==================== Persistence ====================

bool CommandHistoryService::saveToFile(const std::string& filePath) const
{
    DapJsonArray array;
    {
        std::lock_guard<std::mutex> lk(m_mutex);
        array = toJsonArray();
    }

    DapJsonDocument doc(array);
    std::string jsonStr = doc.toJson();

    std::ofstream file(filePath);
    if(!file.is_open())
    {
        dapWarning() << LOG_TAG << "Cannot open file for writing:" << filePath;
        return false;
    }

    file << jsonStr;
    file.close();

    dapInfo() << LOG_TAG << "Saved" << array.size() << "entries to:" << filePath;
    return true;
}

bool CommandHistoryService::loadFromFile(const std::string& filePath)
{
    std::ifstream file(filePath);
    if(!file.is_open())
    {
        dapDebug() << LOG_TAG << "File does not exist or cannot open:" << filePath;
        return false;
    }

    std::string data((std::istreambuf_iterator<char>(file)),
                     std::istreambuf_iterator<char>());
    file.close();

    DapJsonDocument doc = DapJsonDocument::fromJson(data);
    if(doc.hasError() || !doc.isArray())
    {
        dapWarning() << LOG_TAG << "JSON parse error in file:" << filePath;
        return false;
    }

    std::lock_guard<std::mutex> lk(m_mutex);

    m_entries.clear();
    m_trackingToBuffer.clear();

    DapJsonArray array = doc.array();
    for(int i = 0; i < array.size(); ++i)
    {
        DapJsonValue value = array.at(i);
        if(value.isObject())
        {
            CommandHistoryEntry entry = CommandHistoryEntry::fromJson(value.toObject());
            if(static_cast<int>(m_entries.size()) < m_maxSize)
                m_entries.push_back(entry);
        }
    }

    dapInfo() << LOG_TAG << "Loaded" << m_entries.size() << "entries from:" << filePath;
    return true;
}

// ==================== Debugging ====================

DapJsonArray CommandHistoryService::toJsonArray() const
{
    std::lock_guard<std::mutex> lk(m_mutex);
    DapJsonArray array;
    for(const auto& entry : m_entries)
    {
        array.append(DapJsonValue(entry.toJson()));
    }
    return array;
}

// ==================== Private ====================

int CommandHistoryService::addEntry(const CommandHistoryEntry& entry)
{
    if(static_cast<int>(m_entries.size()) >= m_maxSize)
    {
        m_entries.erase(m_entries.begin());

        std::map<int, int> newMap;
        for(auto it = m_trackingToBuffer.begin(); it != m_trackingToBuffer.end(); ++it)
        {
            int newIndex = it->second - 1;
            if(newIndex >= 0)
                newMap[it->first] = newIndex;
        }
        m_trackingToBuffer = newMap;
    }

    m_entries.push_back(entry);
    return static_cast<int>(m_entries.size()) - 1;
}

int CommandHistoryService::findByTrackingIndex(int trackingIndex) const
{
    auto it = m_trackingToBuffer.find(trackingIndex);
    return it != m_trackingToBuffer.end() ? it->second : -1;
}

DapJsonValue CommandHistoryService::truncateResponse(const DapJsonValue& response)
{
    if(response.isString())
    {
        std::string str = response.toString();
        if(static_cast<int>(str.size()) > MAX_RESPONSE_SIZE)
        {
            return DapJsonValue(str.substr(0, static_cast<size_t>(MAX_RESPONSE_SIZE)) + "... [truncated]");
        }
    }
    return response;
}

std::string CommandHistoryService::sessionSourceToString(int source)
{
    switch(static_cast<SessionSource>(source))
    {
    case SessionSource::UI:       return "UI";
    case SessionSource::Web3:     return "Web3";
    case SessionSource::Internal: return "Internal";
    case SessionSource::Script:   return "Script";
    default:                      return "Unknown";
    }
}

} // namespace CommandExecution
