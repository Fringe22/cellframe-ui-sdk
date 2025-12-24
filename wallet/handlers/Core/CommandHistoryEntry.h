/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#ifndef COMMAND_HISTORY_ENTRY_H
#define COMMAND_HISTORY_ENTRY_H

#include <QString>
#include <QVariant>
#include <QVariantMap>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonValue>
#include <QDateTime>

namespace CommandExecution {

/**
 * @brief Entry in command execution history (ring buffer)
 * 
 * Contains complete information about a single command execution:
 * - Identification (requestId, commandName)
 * - Timing (start, end, duration)
 * - Operation context (params, wallet, network, node)
 * - Session data (id, source, peer metadata)
 * - Result (success, error, response)
 */
struct CommandHistoryEntry {
    // === Identification ===
    QString requestId;              ///< Unique request ID
    QString commandName;            ///< Command class name (e.g., "DapTxCreate")
    
    // === Timing ===
    qint64 timestampStart = 0;      ///< Unix ms when command started
    qint64 timestampEnd = 0;        ///< Unix ms when command completed
    qint64 durationMs = 0;          ///< Execution duration in milliseconds
    
    // === Operation Context ===
    QVariantMap params;             ///< Command parameters
    QString queueHash;              ///< Queue hash if applicable
    QString walletAddress;          ///< Wallet address used
    QString network;                ///< Network name
    QString nodeUrl;                ///< Node URL used
    QString nodeMode;               ///< LOCAL / REMOTE
    
    // === Session Data ===
    QString sessionId;              ///< Session identifier
    QString sessionSource;          ///< UI, Web3Http, Web3WC, Internal, Script
    QString sessionDisplayName;     ///< Human readable session name
    QJsonObject peerMetadata;       ///< dApp metadata for Web3 sessions
    
    // === Execution Result ===
    bool completed = false;         ///< Command has completed (vs still pending)
    bool success = false;           ///< Command succeeded
    int errorCode = 0;              ///< Error code if failed
    QString errorMessage;           ///< Error message if failed
    QVariant response;              ///< Full response data (truncated for large responses)
    QString txHash;                 ///< Transaction hash if applicable
    
    /**
     * @brief Serialize entry to JSON
     */
    QJsonObject toJson() const {
        QJsonObject json;
        
        // Identification
        json["requestId"] = requestId;
        json["commandName"] = commandName;
        
        // Timing
        json["timestampStart"] = timestampStart;
        json["timestampEnd"] = timestampEnd;
        json["durationMs"] = durationMs;
        
        // Operation context
        json["params"] = QJsonObject::fromVariantMap(params);
        json["queueHash"] = queueHash;
        json["walletAddress"] = walletAddress;
        json["network"] = network;
        json["nodeUrl"] = nodeUrl;
        json["nodeMode"] = nodeMode;
        
        // Session data
        json["sessionId"] = sessionId;
        json["sessionSource"] = sessionSource;
        json["sessionDisplayName"] = sessionDisplayName;
        json["peerMetadata"] = peerMetadata;
        
        // Result
        json["completed"] = completed;
        json["success"] = success;
        json["errorCode"] = errorCode;
        json["errorMessage"] = errorMessage;
        json["txHash"] = txHash;
        
        // Response - store as string if it's a QByteArray or convert to JSON
        if (response.typeId() == QMetaType::QByteArray) {
            json["response"] = QString::fromUtf8(response.toByteArray());
        } else if (response.typeId() == QMetaType::QJsonObject) {
            json["response"] = response.toJsonObject();
        } else if (response.typeId() == QMetaType::QJsonArray) {
            json["response"] = response.toJsonArray();
        } else if (response.canConvert<QVariantMap>()) {
            json["response"] = QJsonObject::fromVariantMap(response.toMap());
        } else {
            json["response"] = response.toString();
        }
        
        return json;
    }
    
    /**
     * @brief Deserialize entry from JSON
     */
    static CommandHistoryEntry fromJson(const QJsonObject& json) {
        CommandHistoryEntry entry;
        
        // Identification
        entry.requestId = json["requestId"].toString();
        entry.commandName = json["commandName"].toString();
        
        // Timing
        entry.timestampStart = static_cast<qint64>(json["timestampStart"].toDouble());
        entry.timestampEnd = static_cast<qint64>(json["timestampEnd"].toDouble());
        entry.durationMs = static_cast<qint64>(json["durationMs"].toDouble());
        
        // Operation context
        entry.params = json["params"].toObject().toVariantMap();
        entry.queueHash = json["queueHash"].toString();
        entry.walletAddress = json["walletAddress"].toString();
        entry.network = json["network"].toString();
        entry.nodeUrl = json["nodeUrl"].toString();
        entry.nodeMode = json["nodeMode"].toString();
        
        // Session data
        entry.sessionId = json["sessionId"].toString();
        entry.sessionSource = json["sessionSource"].toString();
        entry.sessionDisplayName = json["sessionDisplayName"].toString();
        entry.peerMetadata = json["peerMetadata"].toObject();
        
        // Result
        entry.completed = json["completed"].toBool();
        entry.success = json["success"].toBool();
        entry.errorCode = json["errorCode"].toInt();
        entry.errorMessage = json["errorMessage"].toString();
        entry.txHash = json["txHash"].toString();
        
        // Response
        QJsonValue respValue = json["response"];
        if (respValue.isObject()) {
            entry.response = respValue.toObject().toVariantMap();
        } else if (respValue.isArray()) {
            entry.response = respValue.toArray().toVariantList();
        } else {
            entry.response = respValue.toString();
        }
        
        return entry;
    }
    
    /**
     * @brief Convert to QVariantMap for QML/debugging
     */
    QVariantMap toVariantMap() const {
        QVariantMap map;
        
        map["requestId"] = requestId;
        map["commandName"] = commandName;
        map["timestampStart"] = timestampStart;
        map["timestampEnd"] = timestampEnd;
        map["durationMs"] = durationMs;
        map["params"] = params;
        map["queueHash"] = queueHash;
        map["walletAddress"] = walletAddress;
        map["network"] = network;
        map["nodeUrl"] = nodeUrl;
        map["nodeMode"] = nodeMode;
        map["sessionId"] = sessionId;
        map["sessionSource"] = sessionSource;
        map["sessionDisplayName"] = sessionDisplayName;
        map["peerMetadata"] = peerMetadata.toVariantMap();
        map["completed"] = completed;
        map["success"] = success;
        map["errorCode"] = errorCode;
        map["errorMessage"] = errorMessage;
        map["txHash"] = txHash;
        map["response"] = response;
        
        // Add human-readable timestamp
        if (timestampStart > 0) {
            map["startTimeStr"] = QDateTime::fromMSecsSinceEpoch(timestampStart)
                                      .toString("yyyy-MM-dd hh:mm:ss.zzz");
        }
        if (timestampEnd > 0) {
            map["endTimeStr"] = QDateTime::fromMSecsSinceEpoch(timestampEnd)
                                    .toString("yyyy-MM-dd hh:mm:ss.zzz");
        }
        
        return map;
    }
};

} // namespace CommandExecution

#endif // COMMAND_HISTORY_ENTRY_H


