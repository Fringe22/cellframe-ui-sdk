/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 * 
 * Common types for WebSocket module
 */

#ifndef DAP_WS_TYPES_H
#define DAP_WS_TYPES_H

#include <QString>
#include <QJsonObject>
#include <functional>

namespace DapWebSocket {

/**
 * @brief WebSocket connection state
 */
enum class ConnectionState {
    Disconnected,
    Connecting,
    Connected,
    Reconnecting
};

/**
 * @brief Configuration for WebSocket client
 */
struct ClientConfig {
    QString url;                            // WebSocket URL (ws:// or wss://)
    int pingIntervalMs = 30000;             // Ping interval (30 seconds default)
    int reconnectMaxAttempts = 5;           // Maximum reconnect attempts
    int reconnectBaseDelayMs = 1000;        // Base delay for exponential backoff
    int reconnectMaxDelayMs = 30000;        // Maximum reconnect delay
    bool autoReconnect = true;              // Enable auto-reconnect
    QString userAgent = "Cellframe/1.0";    // User-Agent header
    QString origin;                         // Origin header (optional)
    
    // SSL options
    bool verifyPeer = true;                 // Verify SSL peer
    
    ClientConfig() = default;
    explicit ClientConfig(const QString& wsUrl) : url(wsUrl) {}
};

/**
 * @brief JSON-RPC request/response callback
 */
using JsonRpcCallback = std::function<void(const QJsonObject& response)>;

/**
 * @brief Message received callback
 */
using MessageCallback = std::function<void(const QString& message)>;

/**
 * @brief Binary message received callback
 */
using BinaryMessageCallback = std::function<void(const QByteArray& data)>;

/**
 * @brief JSON-RPC error codes
 */
namespace JsonRpcError {
    constexpr int PARSE_ERROR = -32700;
    constexpr int INVALID_REQUEST = -32600;
    constexpr int METHOD_NOT_FOUND = -32601;
    constexpr int INVALID_PARAMS = -32602;
    constexpr int INTERNAL_ERROR = -32603;
}

/**
 * @brief Helper to create JSON-RPC error object
 */
inline QJsonObject createJsonRpcError(int code, const QString& message) {
    QJsonObject error;
    error["code"] = code;
    error["message"] = message;
    return error;
}

} // namespace DapWebSocket

#endif // DAP_WS_TYPES_H

