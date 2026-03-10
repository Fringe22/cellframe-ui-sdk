/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef COMMAND_HISTORY_ENTRY_H
#define COMMAND_HISTORY_ENTRY_H

#include <DapJsonCpp/DapJsonObject.h>
#include <DapJsonCpp/DapJsonArray.h>
#include <DapJsonCpp/DapJsonValue.h>
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace CommandExecution {

/**
 * @brief Entry in command execution history (ring buffer)
 */
struct CommandHistoryEntry
{
    // === Identification ===
    std::string requestId;
    std::string commandName;

    // === Timing ===
    int64_t timestampStart = 0;
    int64_t timestampEnd = 0;
    int64_t durationMs = 0;

    // === Operation Context ===
    DapJsonObject params;
    std::string queueHash;
    std::string walletAddress;
    std::string network;
    std::string nodeUrl;
    std::string nodeMode;

    // === Session Data ===
    std::string sessionId;
    std::string sessionSource;
    std::string sessionDisplayName;
    DapJsonObject peerMetadata;

    // === Execution Result ===
    bool completed = false;
    bool success = false;
    int errorCode = 0;
    std::string errorMessage;
    DapJsonValue response;
    std::string txHash;

    DapJsonObject toJson() const
    {
        DapJsonObject json;

        json.insert("requestId", requestId);
        json.insert("commandName", commandName);

        json.insert("timestampStart", static_cast<double>(timestampStart));
        json.insert("timestampEnd", static_cast<double>(timestampEnd));
        json.insert("durationMs", static_cast<double>(durationMs));

        json.insert("params", DapJsonValue(params));
        json.insert("queueHash", queueHash);
        json.insert("walletAddress", walletAddress);
        json.insert("network", network);
        json.insert("nodeUrl", nodeUrl);
        json.insert("nodeMode", nodeMode);

        json.insert("sessionId", sessionId);
        json.insert("sessionSource", sessionSource);
        json.insert("sessionDisplayName", sessionDisplayName);
        json.insert("peerMetadata", DapJsonValue(peerMetadata));

        json.insert("completed", completed);
        json.insert("success", success);
        json.insert("errorCode", static_cast<int64_t>(errorCode));
        json.insert("errorMessage", errorMessage);
        json.insert("txHash", txHash);
        json.insert("response", response);

        return json;
    }

    static CommandHistoryEntry fromJson(const DapJsonObject& json)
    {
        CommandHistoryEntry entry;

        entry.requestId = json.value("requestId").toString();
        entry.commandName = json.value("commandName").toString();

        entry.timestampStart = static_cast<int64_t>(json.value("timestampStart").toDouble());
        entry.timestampEnd = static_cast<int64_t>(json.value("timestampEnd").toDouble());
        entry.durationMs = static_cast<int64_t>(json.value("durationMs").toDouble());

        if(json.value("params").isObject())
            entry.params = json.value("params").toObject();
        entry.queueHash = json.value("queueHash").toString();
        entry.walletAddress = json.value("walletAddress").toString();
        entry.network = json.value("network").toString();
        entry.nodeUrl = json.value("nodeUrl").toString();
        entry.nodeMode = json.value("nodeMode").toString();

        entry.sessionId = json.value("sessionId").toString();
        entry.sessionSource = json.value("sessionSource").toString();
        entry.sessionDisplayName = json.value("sessionDisplayName").toString();
        if(json.value("peerMetadata").isObject())
            entry.peerMetadata = json.value("peerMetadata").toObject();

        entry.completed = json.value("completed").toBool();
        entry.success = json.value("success").toBool();
        entry.errorCode = json.value("errorCode").toInt();
        entry.errorMessage = json.value("errorMessage").toString();
        entry.txHash = json.value("txHash").toString();
        entry.response = json.value("response");

        return entry;
    }

    DapJsonObject toInfoJson() const
    {
        DapJsonObject map = toJson();

        auto formatTime = [](int64_t ms) -> std::string
        {
            if(ms <= 0) return {};
            std::time_t t = static_cast<std::time_t>(ms / 1000);
            std::tm* tm = std::localtime(&t);
            if(!tm) return {};
            char buf[64];
            int millis = static_cast<int>(ms % 1000);
            size_t len = std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm);
            if(len == 0) return {};
            std::ostringstream ss;
            ss << std::string(buf, len) << "." << std::setw(3) << std::setfill('0') << millis;
            return ss.str();
        };

        if(timestampStart > 0)
            map.insert("startTimeStr", formatTime(timestampStart));
        if(timestampEnd > 0)
            map.insert("endTimeStr", formatTime(timestampEnd));

        return map;
    }
};

} // namespace CommandExecution

#endif // COMMAND_HISTORY_ENTRY_H
