/*
 * Authors:
 * Copyright (c) DeM Labs Inc.
 * License: GNU General Public License
 */

#include "DapWsClient.h"

#include <QNetworkRequest>
#include <QSslConfiguration>
#include <QSslSocket>
#include <QDebug>

#define LOG_TAG "[DapWsClient]"

namespace DapWebSocket {

DapWsClient::DapWsClient(QObject* parent)
    : QObject(parent)
    , m_socket(new QWebSocket(QString(), QWebSocketProtocol::VersionLatest, this))
    , m_pingTimer(new QTimer(this))
    , m_reconnectTimer(new QTimer(this))
{
    // Verify SSL support at runtime
    if (!QSslSocket::supportsSsl()) {
        qWarning() << LOG_TAG << "SSL NOT SUPPORTED!"
                   << "Build:" << QSslSocket::sslLibraryBuildVersionString()
                   << "Runtime:" << QSslSocket::sslLibraryVersionString();
    }
    
    // Connect socket signals
    QObject::connect(m_socket, &QWebSocket::connected, 
                     this, &DapWsClient::onSocketConnected);
    QObject::connect(m_socket, &QWebSocket::disconnected, 
                     this, &DapWsClient::onSocketDisconnected);
    QObject::connect(m_socket, &QWebSocket::errorOccurred, 
                     this, &DapWsClient::onSocketError);
    QObject::connect(m_socket, &QWebSocket::textMessageReceived, 
                     this, &DapWsClient::onSocketTextMessage);
    QObject::connect(m_socket, &QWebSocket::binaryMessageReceived, 
                     this, &DapWsClient::onSocketBinaryMessage);
    QObject::connect(m_socket, &QWebSocket::sslErrors, 
                     this, &DapWsClient::onSslErrors);
    
    // Setup timers
    m_pingTimer->setInterval(m_config.pingIntervalMs);
    QObject::connect(m_pingTimer, &QTimer::timeout, this, &DapWsClient::onPingTimeout);
    
    m_reconnectTimer->setSingleShot(true);
    QObject::connect(m_reconnectTimer, &QTimer::timeout, this, &DapWsClient::onReconnectTimeout);
}

DapWsClient::DapWsClient(const ClientConfig& config, QObject* parent)
    : DapWsClient(parent)
{
    setConfig(config);
}

DapWsClient::~DapWsClient() {
    m_shouldReconnect = false;
    m_pingTimer->stop();
    m_reconnectTimer->stop();
    
    if (m_socket->state() == QAbstractSocket::ConnectedState) {
        m_socket->close();
    }
}

void DapWsClient::setConfig(const ClientConfig& config) {
    m_config = config;
    m_pingTimer->setInterval(m_config.pingIntervalMs);
}

ConnectionState DapWsClient::state() const {
    QMutexLocker locker(&m_mutex);
    return m_state;
}

bool DapWsClient::isConnected() const {
    QMutexLocker locker(&m_mutex);
    return m_state == ConnectionState::Connected;
}

void DapWsClient::connect(const QString& url) {
    QString targetUrl = url.isEmpty() ? m_config.url : url;
    
    if (targetUrl.isEmpty()) {
        qWarning() << LOG_TAG << "Cannot connect: URL is empty";
        emit errorOccurred("Connection URL is empty");
        return;
    }
    
    // Store URL in config if provided
    if (!url.isEmpty()) {
        m_config.url = url;
    }
    
    // Check SSL for wss://
    if (targetUrl.startsWith("wss://") && !QSslSocket::supportsSsl()) {
        QString errorMsg = "SSL not supported for secure WebSocket connection";
        qCritical() << LOG_TAG << errorMsg;
        emit errorOccurred(errorMsg);
        return;
    }
    
    setState(ConnectionState::Connecting);
    m_shouldReconnect = m_config.autoReconnect;
    
    // Build final URL (subclasses can override for custom auth)
    QUrl wsUrl = buildConnectionUrl(targetUrl);
    
    if (!wsUrl.isValid()) {
        qCritical() << LOG_TAG << "Invalid URL:" << targetUrl;
        emit errorOccurred("Invalid WebSocket URL");
        setState(ConnectionState::Disconnected);
        return;
    }
    
    qInfo() << LOG_TAG << "Connecting to:" << wsUrl.toString(QUrl::RemoveQuery).left(80);
    
    // Create and configure request
    QNetworkRequest request(wsUrl);
    configureRequest(request);
    
    // Configure SSL for secure connections
    if (wsUrl.scheme() == "wss") {
        QSslConfiguration sslConfig = QSslConfiguration::defaultConfiguration();
        sslConfig.setPeerVerifyMode(m_config.verifyPeer 
                                    ? QSslSocket::VerifyPeer 
                                    : QSslSocket::VerifyNone);
        sslConfig.setProtocol(QSsl::TlsV1_2OrLater);
        request.setSslConfiguration(sslConfig);
    }
    
    m_socket->open(request);
}

void DapWsClient::disconnect(bool disableReconnect) {
    if (disableReconnect) {
        m_shouldReconnect = false;
    }
    
    m_pingTimer->stop();
    m_reconnectTimer->stop();
    
    if (m_socket->state() == QAbstractSocket::ConnectedState ||
        m_socket->state() == QAbstractSocket::ConnectingState) {
        m_socket->close();
    } else {
        setState(ConnectionState::Disconnected);
    }
}

bool DapWsClient::sendTextMessage(const QString& message) {
    if (!isConnected()) {
        qWarning() << LOG_TAG << "Cannot send: not connected";
        return false;
    }
    
    qint64 bytesSent = m_socket->sendTextMessage(message);
    return bytesSent > 0;
}

bool DapWsClient::sendBinaryMessage(const QByteArray& data) {
    if (!isConnected()) {
        qWarning() << LOG_TAG << "Cannot send: not connected";
        return false;
    }
    
    qint64 bytesSent = m_socket->sendBinaryMessage(data);
    return bytesSent > 0;
}

QUrl DapWsClient::buildConnectionUrl(const QString& baseUrl) {
    // Default implementation - just use the URL as-is
    // Subclasses can override for custom auth (e.g., JWT tokens)
    return QUrl(baseUrl);
}

void DapWsClient::configureRequest(QNetworkRequest& request) {
    // Set default headers
    if (!m_config.origin.isEmpty()) {
        request.setRawHeader("Origin", m_config.origin.toUtf8());
    }
    if (!m_config.userAgent.isEmpty()) {
        request.setRawHeader("User-Agent", m_config.userAgent.toUtf8());
    }
}

void DapWsClient::onConnectedInternal() {
    // Default implementation - do nothing
    // Subclasses can override for custom handling
}

void DapWsClient::onDisconnectedInternal() {
    // Default implementation - do nothing
    // Subclasses can override for custom handling
}

void DapWsClient::onSocketConnected() {
    qInfo() << LOG_TAG << "Connected to server";
    
    m_reconnectAttempts = 0;
    setState(ConnectionState::Connected);
    m_pingTimer->start();
    
    onConnectedInternal();
    emit connected();
}

void DapWsClient::onSocketDisconnected() {
    qInfo() << LOG_TAG << "Disconnected from server";
    
    m_pingTimer->stop();
    
    ConnectionState prevState = m_state;
    setState(ConnectionState::Disconnected);
    
    onDisconnectedInternal();
    emit disconnected();
    
    // Attempt reconnect if appropriate
    if (m_shouldReconnect && m_reconnectAttempts < m_config.reconnectMaxAttempts) {
        scheduleReconnect();
    }
}

void DapWsClient::onSocketError(QAbstractSocket::SocketError error) {
    QString errorMsg = m_socket->errorString();
    qCritical() << LOG_TAG << "Socket error:" << error << "-" << errorMsg;
    emit errorOccurred(errorMsg);
}

void DapWsClient::onSocketTextMessage(const QString& message) {
    emit textMessageReceived(message);
}

void DapWsClient::onSocketBinaryMessage(const QByteArray& data) {
    emit binaryMessageReceived(data);
}

void DapWsClient::onSslErrors(const QList<QSslError>& errors) {
    for (const QSslError& err : errors) {
        qWarning() << LOG_TAG << "SSL Error:" << err.errorString();
    }
}

void DapWsClient::onPingTimeout() {
    if (isConnected()) {
        m_socket->ping();
    }
}

void DapWsClient::onReconnectTimeout() {
    if (!m_shouldReconnect) {
        return;
    }
    
    qInfo() << LOG_TAG << "Attempting reconnect" 
            << m_reconnectAttempts << "/" << m_config.reconnectMaxAttempts;
    
    setState(ConnectionState::Reconnecting);
    connect();
}

void DapWsClient::setState(ConnectionState state) {
    QMutexLocker locker(&m_mutex);
    if (m_state != state) {
        m_state = state;
        locker.unlock();
        emit stateChanged(state);
    }
}

void DapWsClient::scheduleReconnect() {
    m_reconnectAttempts++;
    
    // Exponential backoff with max limit
    int delay = qMin(m_config.reconnectBaseDelayMs * (1 << m_reconnectAttempts),
                     m_config.reconnectMaxDelayMs);
    
    qInfo() << LOG_TAG << "Scheduling reconnect in" << delay << "ms"
            << "(attempt" << m_reconnectAttempts << ")";
    
    m_reconnectTimer->start(delay);
}

} // namespace DapWebSocket

