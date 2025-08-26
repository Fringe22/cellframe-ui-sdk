#include "DapWebSecureClient.h"
#include <QDebug>
#include <QTimer>
#include <QSslError>
#include <QUrl>
#include <QNetworkRequest>
#include <QJsonDocument>

#define DEBUG qDebug() << "[Web3Client] [" << __func__ << "] "
#define WARNING qWarning() << "[Web3Client] [" << __func__ << "] "

DapWebSecureClient::DapWebSecureClient(QObject *parent)
    : DapWebSecurityBase{parent}
    , m_keyProvider(nullptr)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_clientPrivateKey(nullptr)
    , m_connectionState(DapWeb3ClientState::Disconnected)
    , m_serverUrl(DEFAULT_SERVER_URL)
    , m_requestTimeoutMs(DEFAULT_REQUEST_TIMEOUT_MS)
    , m_autoReconnectEnabled(false)
    , m_requestTimer(new QTimer(this))
{
    // Setup network manager
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &DapWebSecureClient::onNetworkReplyFinished);
    
    // Setup timeout timer
    m_requestTimer->setSingleShot(true);
    connect(m_requestTimer, &QTimer::timeout, this, &DapWebSecureClient::onRequestTimeout);
    
    DEBUG << "DapWebSecureClient created (STUB VERSION)";
}

DapWebSecureClient::~DapWebSecureClient()
{
    // Simplified cleanup for stub version
    if (m_clientPrivateKey) {
        // Note: In stub version, we don't actually manage real keys
        m_clientPrivateKey = nullptr;
    }
    
    DEBUG << "DapWebSecureClient destroyed";
}

bool DapWebSecureClient::initialize(IDapWeb3ClientKeyProvider* keyProvider, const QString& serverUrl)
{
    if (!keyProvider) {
        WARNING << "Key provider is null";
        return false;
    }
    
    m_keyProvider = keyProvider;
    
    if (!serverUrl.isEmpty()) {
        m_serverUrl = serverUrl;
    }
    
    DEBUG << "Initialized with server URL:" << m_serverUrl;
    DEBUG << "Client public key:" << m_keyProvider->getClientPublicKeyHex().left(32) + "...";
    
    // For stub version, we simulate successful key loading
    // In real implementation, this would load and validate actual keys
    m_clientPrivateKey = (dap_enc_key_t*)0x12345678; // Dummy pointer for stub
    
    DEBUG << "Client initialized successfully (STUB)";
    return true;
}

void DapWebSecureClient::setKeyProvider(IDapWeb3ClientKeyProvider* keyProvider)
{
    m_keyProvider = keyProvider;
}

void DapWebSecureClient::setServerUrl(const QString& url)
{
    m_serverUrl = url;
    DEBUG << "Server URL set to:" << m_serverUrl;
}

void DapWebSecureClient::setClientId(const QString& clientId)
{
    m_clientId = clientId;
    DEBUG << "Client ID set to:" << m_clientId;
}

void DapWebSecureClient::connectToServer()
{
    if (m_connectionState != DapWeb3ClientState::Disconnected) {
        WARNING << "Already connected or connecting";
        return;
    }
    
    DEBUG << "Connecting to server:" << m_serverUrl;
    setState(DapWeb3ClientState::Connecting);
    
    // Start handshake process
    sendHandshakeRequest();
}

void DapWebSecureClient::disconnect()
{
    DEBUG << "Disconnecting from server";
    
    setState(DapWeb3ClientState::Disconnected);
    m_sessionToken.clear();
    m_serverPublicKey.clear();
    
    // Cancel any pending requests
    for (QNetworkReply* reply : m_pendingRequests) {
        reply->abort();
        reply->deleteLater();
    }
    m_pendingRequests.clear();
    
    emit disconnected("User requested disconnect");
}

DapWeb3ClientState DapWebSecureClient::getConnectionState() const
{
    return m_connectionState;
}

QString DapWebSecureClient::getSessionToken() const
{
    return m_sessionToken;
}

void DapWebSecureClient::sendHandshakeRequest()
{
    if (!m_keyProvider) {
        handleConnectionError("No key provider configured");
        return;
    }
    
    DEBUG << "Sending handshake request";
    setState(DapWeb3ClientState::HandshakeInProgress);
    
    // Create handshake URL with parameters
    QUrlQuery query;
    query.addQueryItem("method", "Handshake");
    
    // Используем динамический client ID, полученный из Connect ответа
    QString clientId = m_clientId.isEmpty() ? "test_client_fallback_001" : m_clientId;
    DEBUG << "Using client ID for handshake:" << clientId;
    query.addQueryItem("id", clientId);
    
    query.addQueryItem("publicKey", m_keyProvider->getClientPublicKeyHex());
    query.addQueryItem("applicationName", "Web3TestClient");
    query.addQueryItem("allowedCommands", "getBalance,getNetworkInfo");
    
    QString url = m_serverUrl + "/?" + query.toString();
    
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");
    request.setRawHeader("User-Agent", "DapWebSecureClient/1.0 (Stub)");
    
    QNetworkReply* reply = m_networkManager->get(request);
    m_pendingRequests.insert(reply);
    
    // Start timeout timer
    m_requestTimer->start(m_requestTimeoutMs);
    
    DEBUG << "Handshake request sent to:" << url;
}

void DapWebSecureClient::processHandshakeResponse(const QJsonObject& response)
{
    DEBUG << "Processing handshake response";
    
    if (response["success"].toBool()) {
        // Extract session information
        m_sessionToken = response["nonce"].toString(); // Using nonce as session token for stub
        QString serverPublicKey = response["serverPublicKey"].toString();
        
        if (!serverPublicKey.isEmpty()) {
            m_serverPublicKey = serverPublicKey;
        }
        
        setState(DapWeb3ClientState::Authenticated);
        
        DEBUG << "Handshake successful!";
        DEBUG << "Session token:" << m_sessionToken.left(16) + "...";
        
        emit handshakeCompleted(m_sessionToken);
        
    } else {
        QString error = response["error"].toString();
        if (error.isEmpty()) {
            error = "Unknown handshake error";
        }
        
        WARNING << "Handshake failed:" << error;
        handleConnectionError("Handshake failed: " + error);
    }
}

bool DapWebSecureClient::verifyServerResponse(const QJsonObject& response)
{
    // Stub implementation - always verify successfully for testing
    Q_UNUSED(response);
    
    DEBUG << "Server response verified (STUB - always true)";
    emit serverResponseVerified(true);
    return true;
}

void DapWebSecureClient::getBalance(const QString& network, const QString& address)
{
    QMap<QString, QString> params;
    params["network"] = network;
    params["address"] = address;
    
    customRequest("getBalance", params);
}

void DapWebSecureClient::createTransaction(const QString& network, const QString& chain,
                                         const QString& fromWallet, const QString& toAddr,
                                         const QString& token, const QString& value)
{
    QMap<QString, QString> params;
    params["network"] = network;
    params["chain"] = chain;
    params["fromWallet"] = fromWallet;
    params["toAddr"] = toAddr;
    params["token"] = token;
    params["value"] = value;
    
    customRequest("createTransaction", params);
}

void DapWebSecureClient::getNetworkInfo(const QString& network)
{
    QMap<QString, QString> params;
    params["network"] = network;
    
    customRequest("getNetworkInfo", params);
}

void DapWebSecureClient::customRequest(const QString& method, const QMap<QString, QString>& params)
{
    if (m_connectionState != DapWeb3ClientState::Authenticated) {
        emit requestFailed(method, "Not authenticated");
        return;
    }
    
    DEBUG << "Making custom request:" << method;
    
    QString url = createSecureUrl(method, params);
    
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/x-www-form-urlencoded");
    request.setRawHeader("User-Agent", "DapWebSecureClient/1.0 (Stub)");
    
    QNetworkReply* reply = m_networkManager->get(request);
    m_pendingRequests.insert(reply);
    
    // Store method name for response processing
    reply->setProperty("method", method);
    
    DEBUG << "Request sent:" << url;
}

QString DapWebSecureClient::createSecureUrl(const QString& method, const QMap<QString, QString>& params)
{
    QUrlQuery query;
    query.addQueryItem("method", method);
    
    // Add all parameters
    for (auto it = params.begin(); it != params.end(); ++it) {
        query.addQueryItem(it.key(), it.value());
    }
    
    // Add authentication parameters
    if (!m_sessionToken.isEmpty()) {
        query.addQueryItem("sessionToken", m_sessionToken);
    }
    
    // Add timestamp
    query.addQueryItem("timestamp", QString::number(QDateTime::currentMSecsSinceEpoch()));
    
    // Add nonce
    query.addQueryItem("nonce", generateSecureNonce());
    
    return m_serverUrl + "/?" + query.toString();
}

QByteArray DapWebSecureClient::signRequestData(const QString& method, const QMap<QString, QString>& params,
                                              const QString& timestamp, const QString& nonce)
{
    // Stub implementation - return dummy signature
    Q_UNUSED(method);
    Q_UNUSED(params);
    Q_UNUSED(timestamp);
    Q_UNUSED(nonce);
    
    DEBUG << "Creating request signature (STUB)";
    
    // Return dummy signature bytes
    return QByteArray::fromHex("aabbccddeeff1122334455667788990011223344556677889900aabbccddeeff");
}

void DapWebSecureClient::setState(DapWeb3ClientState newState)
{
    if (m_connectionState != newState) {
        DapWeb3ClientState oldState = m_connectionState;
        m_connectionState = newState;
        
        emit connectionStateChanged(newState, oldState);
    }
}

void DapWebSecureClient::handleConnectionError(const QString& error)
{
    WARNING << "Connection error:" << error;
    
    setState(DapWeb3ClientState::Error);
    emit requestFailed("connection", error);
    
    if (m_autoReconnectEnabled) {
        DEBUG << "Auto-reconnect enabled, will retry in 5 seconds";
        QTimer::singleShot(5000, this, &DapWebSecureClient::connectToServer);
    }
}

void DapWebSecureClient::resetConnection()
{
    DEBUG << "Resetting connection";
    
    m_sessionToken.clear();
    m_serverPublicKey.clear();
    setState(DapWeb3ClientState::Disconnected);
}

void DapWebSecureClient::onNetworkReplyFinished()
{
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    
    m_pendingRequests.remove(reply);
    reply->deleteLater();
    
    // Stop timeout timer if no more pending requests
    if (m_pendingRequests.isEmpty()) {
        m_requestTimer->stop();
    }
    
    QString method = reply->property("method").toString();
    if (method.isEmpty()) {
        method = "Handshake"; // Default for handshake responses
    }
    
    processResponse(reply, method);
}

void DapWebSecureClient::processResponse(QNetworkReply* reply, const QString& method)
{
    if (reply->error() != QNetworkReply::NoError) {
        WARNING << "Network error for" << method << ":" << reply->errorString();
        emit requestFailed(method, reply->errorString());
        
        if (method == "Handshake") {
            handleConnectionError("Handshake network error: " + reply->errorString());
        }
        return;
    }
    
    QByteArray responseData = reply->readAll();
    DEBUG << "Response received for" << method << ":" << responseData.size() << "bytes";
    
    // Parse JSON response
    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    if (!doc.isObject()) {
        WARNING << "Invalid JSON response for" << method;
        emit requestFailed(method, "Invalid JSON response");
        return;
    }
    
    QJsonObject response = doc.object();
    
    // Handle handshake response specially
    if (method == "Handshake") {
        processHandshakeResponse(response);
    } else {
        // Verify server response (stub implementation)
        if (verifyServerResponse(response)) {
            emit requestCompleted(method, response);
        } else {
            emit requestFailed(method, "Server response verification failed");
        }
    }
}

void DapWebSecureClient::onSslErrors(const QList<QSslError>& errors)
{
    WARNING << "SSL errors occurred:";
    for (const QSslError& error : errors) {
        WARNING << " -" << error.errorString();
    }
    
    // For testing purposes, we might want to ignore SSL errors
    // In production, proper SSL verification should be implemented
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (reply) {
        reply->ignoreSslErrors();
    }
}

void DapWebSecureClient::onRequestTimeout()
{
    WARNING << "Request timeout occurred";
    
    // Cancel all pending requests
    for (QNetworkReply* reply : m_pendingRequests) {
        reply->abort();
    }
    
    if (m_connectionState == DapWeb3ClientState::HandshakeInProgress) {
        handleConnectionError("Handshake timeout");
    } else {
        emit requestFailed("timeout", "Request timeout");
    }
}

QString DapWebSecureClient::getClientPublicKeyHex()
{
    if (!m_keyProvider) {
        return QString();
    }
    
    return m_keyProvider->getClientPublicKeyHex();
}

bool DapWebSecureClient::verifyOwnSignature(const QByteArray& data, const QByteArray& signature)
{
    // Stub implementation - always verify successfully
    Q_UNUSED(data);
    Q_UNUSED(signature);
    
    DEBUG << "Own signature verified (STUB - always true)";
    return true;
}

void DapWebSecureClient::setRequestTimeout(int timeoutMs)
{
    m_requestTimeoutMs = timeoutMs;
    DEBUG << "Request timeout set to" << timeoutMs << "ms";
}

void DapWebSecureClient::setAutoReconnect(bool enabled)
{
    m_autoReconnectEnabled = enabled;
    DEBUG << "Auto-reconnect" << (enabled ? "enabled" : "disabled");
}

void DapWebSecureClient::sendRequest(const QString& url, const QString& method)
{
    Q_UNUSED(url);
    Q_UNUSED(method);
    // This method is implemented via other methods in our stub version
}

// Additional stub implementations for missing DAP functions
namespace {
    void stub_log_info(const QString& message) {
        qDebug() << "[DAP_STUB]" << message;
    }
}