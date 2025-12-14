/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 * 
 * Worker wrapper for running DapWsClient in a dedicated thread
 */

#ifndef DAP_WS_CLIENT_WORKER_H
#define DAP_WS_CLIENT_WORKER_H

#include <QObject>
#include <QThread>
#include <QMutex>
#include <functional>

#include "DapWsClient.h"

namespace DapWebSocket {

/**
 * @brief Worker that runs DapWsClient in a dedicated thread
 * 
 * This ensures WebSocket communication continues even when
 * the main Qt event loop is paused (e.g., on Android background).
 * 
 * All public methods are thread-safe and forward calls to the worker thread.
 */
class DapWsClientWorker : public QObject {
    Q_OBJECT

public:
    /**
     * @brief Factory function to create custom client instances
     * Return your DapWsClient subclass from this function
     */
    using ClientFactory = std::function<DapWsClient*()>;
    
    /**
     * @brief Create worker with default DapWsClient
     */
    explicit DapWsClientWorker(QObject* parent = nullptr);
    
    /**
     * @brief Create worker with custom client factory
     * @param factory Function that creates the client instance
     */
    explicit DapWsClientWorker(ClientFactory factory, QObject* parent = nullptr);
    
    ~DapWsClientWorker() override;
    
    /**
     * @brief Set configuration before starting
     */
    void setConfig(const ClientConfig& config);
    
    /**
     * @brief Start the worker thread
     * Creates the client and moves it to the thread
     */
    void start();
    
    /**
     * @brief Stop the worker thread
     */
    void stop();
    
    /**
     * @brief Check if worker is running
     */
    bool isRunning() const;
    
    /**
     * @brief Check if client is connected
     */
    bool isConnected() const;
    
    /**
     * @brief Get current connection state
     */
    ConnectionState state() const;
    
    /**
     * @brief Get the underlying client (use with caution - runs in different thread!)
     */
    DapWsClient* client() const { return m_client; }
    
public slots:
    /**
     * @brief Connect to server (thread-safe)
     */
    void connect(const QString& url = QString());
    
    /**
     * @brief Disconnect from server (thread-safe)
     */
    void disconnect(bool disableReconnect = true);
    
    /**
     * @brief Send text message (thread-safe)
     */
    void sendTextMessage(const QString& message);
    
    /**
     * @brief Send binary message (thread-safe)
     */
    void sendBinaryMessage(const QByteArray& data);

signals:
    // Forwarded signals from DapWsClient
    void connected();
    void disconnected();
    void errorOccurred(const QString& error);
    void textMessageReceived(const QString& message);
    void binaryMessageReceived(const QByteArray& data);
    void stateChanged(ConnectionState state);
    
    // Internal signals for thread communication
    void doConnect(const QString& url);
    void doDisconnect(bool disableReconnect);
    void doSendText(const QString& message);
    void doSendBinary(const QByteArray& data);

private:
    void setupConnections();
    
    QThread* m_thread = nullptr;
    DapWsClient* m_client = nullptr;
    ClientFactory m_clientFactory;
    ClientConfig m_config;
    
    mutable QMutex m_mutex;
    bool m_started = false;
};

} // namespace DapWebSocket

#endif // DAP_WS_CLIENT_WORKER_H

