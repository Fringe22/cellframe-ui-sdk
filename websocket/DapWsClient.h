/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 * 
 * Generic WebSocket client with reconnection, ping/pong support
 */

#ifndef DAP_WS_CLIENT_H
#define DAP_WS_CLIENT_H

#include <QObject>
#include <QWebSocket>
#include <QTimer>
#include <QMutex>
#include <QUrl>
#include <functional>

#include "DapWsTypes.h"

namespace DapWebSocket {

/**
 * @brief Generic WebSocket client with automatic reconnection
 * 
 * Features:
 * - Automatic reconnection with exponential backoff
 * - Ping/pong keepalive
 * - SSL support
 * - Thread-safe state access
 * 
 * Can be used directly or subclassed for protocol-specific implementations.
 */
class DapWsClient : public QObject {
    Q_OBJECT

public:
    explicit DapWsClient(QObject* parent = nullptr);
    explicit DapWsClient(const ClientConfig& config, QObject* parent = nullptr);
    ~DapWsClient() override;
    
    /**
     * @brief Configure the client
     */
    void setConfig(const ClientConfig& config);
    const ClientConfig& config() const { return m_config; }
    
    /**
     * @brief Get current connection state
     */
    ConnectionState state() const;
    bool isConnected() const;
    
    /**
     * @brief Connect to WebSocket server
     * @param url Optional URL override (uses config URL if empty)
     */
    virtual void connect(const QString& url = QString());
    
    /**
     * @brief Disconnect from server
     * @param disableReconnect If true, prevents auto-reconnect
     */
    virtual void disconnect(bool disableReconnect = true);
    
    /**
     * @brief Send text message
     * @param message Message to send
     * @return true if sent successfully
     */
    bool sendTextMessage(const QString& message);
    
    /**
     * @brief Send binary message
     * @param data Data to send
     * @return true if sent successfully
     */
    bool sendBinaryMessage(const QByteArray& data);
    
    /**
     * @brief Get underlying QWebSocket (use with caution)
     */
    QWebSocket* socket() const { return m_socket; }

signals:
    /**
     * @brief Emitted when connected to server
     */
    void connected();
    
    /**
     * @brief Emitted when disconnected from server
     */
    void disconnected();
    
    /**
     * @brief Emitted on connection error
     * @param error Error message
     */
    void errorOccurred(const QString& error);
    
    /**
     * @brief Emitted when text message received
     * @param message Received message
     */
    void textMessageReceived(const QString& message);
    
    /**
     * @brief Emitted when binary message received
     * @param data Received data
     */
    void binaryMessageReceived(const QByteArray& data);
    
    /**
     * @brief Emitted when connection state changes
     * @param state New state
     */
    void stateChanged(ConnectionState state);

protected:
    /**
     * @brief Build URL for connection (can be overridden for custom auth)
     * @param baseUrl Base URL from config
     * @return URL to connect to
     */
    virtual QUrl buildConnectionUrl(const QString& baseUrl);
    
    /**
     * @brief Configure request before connection (can be overridden for custom headers)
     * @param request Request to configure
     */
    virtual void configureRequest(QNetworkRequest& request);
    
    /**
     * @brief Called when connected (before signal emission)
     */
    virtual void onConnectedInternal();
    
    /**
     * @brief Called when disconnected (before signal emission)
     */
    virtual void onDisconnectedInternal();

private slots:
    void onSocketConnected();
    void onSocketDisconnected();
    void onSocketError(QAbstractSocket::SocketError error);
    void onSocketTextMessage(const QString& message);
    void onSocketBinaryMessage(const QByteArray& data);
    void onSslErrors(const QList<QSslError>& errors);
    void onPingTimeout();
    void onReconnectTimeout();

private:
    void setState(ConnectionState state);
    void scheduleReconnect();
    
    QWebSocket* m_socket = nullptr;
    QTimer* m_pingTimer = nullptr;
    QTimer* m_reconnectTimer = nullptr;
    
    ClientConfig m_config;
    ConnectionState m_state = ConnectionState::Disconnected;
    
    int m_reconnectAttempts = 0;
    bool m_shouldReconnect = true;
    
    mutable QMutex m_mutex;
};

} // namespace DapWebSocket

#endif // DAP_WS_CLIENT_H

